from pathlib import Path
import re

prepared = {}
def stop(message):
    raise SystemExit('STOP: ' + message + '; nessuna modifica')
def read(path):
    p = Path(path)
    if p not in prepared:
        prepared[p] = p.read_text()
    return prepared[p]
def edit(path, pattern, replacement):
    s = read(path)
    if len(re.findall(pattern, s)) != 1:
        stop('contenuto inatteso in ' + path)
    prepared[Path(path)] = re.sub(pattern, lambda m: replacement, s)

stats = 'include/constants/game_stat.h'
edit(stats, r'(?m)^#define NUM_USED_GAME_STATS[ \t]+54[^\n]*$',
     '#define GAME_STAT_COLOSSEUM_REWARDS  54\n'
     '#define NUM_USED_GAME_STATS          55')

common = 'include/constants/flags.h'
frlg = 'include/constants/flags_frlg.h'
read(common)
read(frlg)
retired = re.compile(r'\b(?:FLAG_UNUSED_0x022|FLAG_0x022)\b')
for root in ('include', 'src', 'data'):
    for p in Path(root).rglob('*'):
        if not p.is_file() or p.suffix not in ('.h', '.c', '.inc', '.s', '.json', '.pory'):
            continue
        for n, line in enumerate(p.read_text(errors='replace').splitlines(), 1):
            if not retired.search(line):
                continue
            if p in prepared and re.match(
                r'^\s*#define\s+(?:FLAG_UNUSED_0x022|FLAG_0x022)\b', line):
                continue
            stop(f'flag occupato in {p}:{n}')
for p in (common, frlg):
    for symbol, address in re.findall(
        r'(?m)^#define\s+(FLAG_\w+)\s+(0x[0-9a-fA-F]+)\b', read(p)):
        if int(address, 16) == 0x22 and symbol not in ('FLAG_UNUSED_0x022', 'FLAG_0x022'):
            stop('flag 0x022 gia assegnato a ' + symbol)
edit(frlg, r'(?m)^#define\s+FLAG_0x022\s+0x022[^\n]*$',
     '#define FLAG_COLOSSEUM_REWARDS_INITIALIZED  0x022')
edit(common, r'(?m)^#define\s+FLAG_UNUSED_0x022\s+0x22[^\n]*$',
     '// 0x022 reserved for FLAG_COLOSSEUM_REWARDS_INITIALIZED.')

c = 'src/colosseum_challenger.c'
if 'ColosseumRewards_AddWin' in read(c):
    stop('premi gia installati')
if '#include "constants/items.h"' not in read(c):
    edit(c, r'(?m)^#include "global.h"$',
         '#include "global.h"\n#include "constants/items.h"\n'
         '#include "overworld.h"\n#include "constants/game_stat.h"')
prepared[Path(c)] += '''
// Bits 3-31: unclaimed rewards; bits 0-2: selected reward (0 = not drawn).
static u32 LoadColosseumRewards(void)
{
    if (!FlagGet(FLAG_COLOSSEUM_REWARDS_INITIALIZED))
    {
        SetGameStat(GAME_STAT_COLOSSEUM_REWARDS, 0);
        FlagSet(FLAG_COLOSSEUM_REWARDS_INITIALIZED);
    }
    return GetGameStat(GAME_STAT_COLOSSEUM_REWARDS);
}

void ColosseumRewards_AddWin(void)
{
    u32 data = LoadColosseumRewards();
    if ((data >> 3) < 0x1FFFFFFF)
        SetGameStat(GAME_STAT_COLOSSEUM_REWARDS, data + 8);
}

u16 ColosseumRewards_HasPending(void)
{
    return (LoadColosseumRewards() >> 3) != 0;
}

u16 ColosseumRewards_PrepareItem(void)
{
    static const u16 items[] = {
        ITEM_RARE_CANDY, ITEM_LUXURY_BALL, ITEM_MAX_REVIVE,
        ITEM_PP_UP, ITEM_PP_MAX
    };
    u32 data = LoadColosseumRewards();
    u16 selected = data & 7;
    u16 roll;

    if (!(data >> 3))
        return ITEM_NONE;
    if (selected < 1 || selected > ARRAY_COUNT(items))
    {
        do {
            roll = Random();
        } while (roll >= 65500);
        roll %= 100;
        selected = roll < 22 ? 1 : roll < 44 ? 2
                 : roll < 66 ? 3 : roll < 88 ? 4 : 5;
        SetGameStat(GAME_STAT_COLOSSEUM_REWARDS, (data & ~7) | selected);
    }
    return items[selected - 1];
}

void ColosseumRewards_Consume(void)
{
    u32 data = LoadColosseumRewards();
    if (data >> 3)
        SetGameStat(GAME_STAT_COLOSSEUM_REWARDS, (data & ~7) - 8);
}
'''
h = 'include/colosseum_challenger.h'
edit(h, r'(?m)^#endif[^\n]*$', '''void ColosseumRewards_AddWin(void);
u16 ColosseumRewards_HasPending(void);
u16 ColosseumRewards_PrepareItem(void);
void ColosseumRewards_Consume(void);

#endif // GUARD_COLOSSEUM_CHALLENGER_H''')

specials = 'data/specials.inc'
s = read(specials)
if not re.search(r'(?m)^\s*def_special\s+\w+[^\n]*\s*\Z', s):
    stop('fine della tabella specials diversa dal previsto')
prepared[Path(specials)] = s.rstrip() + '\n' + ''.join(
    '    def_special ' + name + '\n' for name in (
        'ColosseumRewards_AddWin', 'ColosseumRewards_HasPending',
        'ColosseumRewards_PrepareItem', 'ColosseumRewards_Consume'
    )
)

battle = 'data/maps/BattleColosseum_2P_Frlg/scripts.inc'
if not re.search(r'goto_if_ne\s+VAR_RESULT,\s*B_OUTCOME_WON,', read(battle)):
    stop('controllo della vittoria del Colosseo inatteso')
edit(battle,
     r'(?m)^[ \t]*incrementgamestat GAME_STAT_LINK_BATTLE_WINS[ \t]*$',
     '        incrementgamestat GAME_STAT_LINK_BATTLE_WINS\n'
     '        special ColosseumRewards_AddWin')

club = 'data/scripts/cable_club_frlg.inc'
edit(club,
     r'(CableClub_EventScript_HideOrShowMysteryGiftMan_Frlg::\s*'
     r'specialvar VAR_RESULT, )ValidateSavedWonderCard',
     'CableClub_EventScript_HideOrShowMysteryGiftMan_Frlg::\n'
     '    specialvar VAR_RESULT, ColosseumRewards_HasPending')
edit(club,
     r'CableClub_EventScript_MysteryGiftMan_Frlg::\s*trywondercardscript',
'''CableClub_EventScript_MysteryGiftMan_Frlg::
    lock
    faceplayer
    specialvar VAR_RESULT, ColosseumRewards_HasPending
    goto_if_eq VAR_RESULT, FALSE, ColosseumRewards_NoPrize
    msgbox ColosseumRewards_Text_Delivery, MSGBOX_DEFAULT
    specialvar VAR_0x8008, ColosseumRewards_PrepareItem
    checkitemspace VAR_0x8008, 1
    goto_if_eq VAR_RESULT, FALSE, ColosseumRewards_BagFull
    giveitem VAR_0x8008, 1
    goto_if_eq VAR_RESULT, FALSE, ColosseumRewards_BagFull
    special ColosseumRewards_Consume
    specialvar VAR_RESULT, ColosseumRewards_HasPending
    goto_if_eq VAR_RESULT, TRUE, ColosseumRewards_MorePrizes
    msgbox ColosseumRewards_Text_Done, MSGBOX_DEFAULT
    setflag FLAG_HIDE_MG_DELIVERYMEN
    removeobject VAR_LAST_TALKED
    release
    end

ColosseumRewards_MorePrizes::
    msgbox ColosseumRewards_Text_More, MSGBOX_DEFAULT
    release
    end

ColosseumRewards_BagFull::
    msgbox ColosseumRewards_Text_BagFull, MSGBOX_DEFAULT
    release
    end

ColosseumRewards_NoPrize::
    msgbox ColosseumRewards_Text_None, MSGBOX_DEFAULT
    release
    end

ColosseumRewards_Text_Delivery::
    .string "A reward for your COLOSSEUM win!$"

ColosseumRewards_Text_Done::
    .string "That's your last reward for now.\\n"
    .string "Good luck with your next battle!$"

ColosseumRewards_Text_More::
    .string "I have more rewards for you.\\n"
    .string "Talk to me again to collect one!$"

ColosseumRewards_Text_BagFull::
    .string "Your BAG is full.\\n"
    .string "I'll keep your reward safe!$"

ColosseumRewards_Text_None::
    .string "Win a COLOSSEUM battle, then\\n"
    .string "come back for your reward!$"''')

for p, s in prepared.items():
    p.write_text(s)
print('OK: un premio per vittoria; probabilita 22/22/22/22/12; coda salvata')
