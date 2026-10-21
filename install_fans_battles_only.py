from pathlib import Path
import re

p = Path('src/trainer_fan_club.c')
s = p.read_text()

def stop(message):
    raise SystemExit('STOP: ' + message + '; nessuna modifica')

def function_span(signature):
    pattern = r'(?m)^' + re.escape(signature) + r'\s*\{'
    matches = list(re.finditer(pattern, s))
    if len(matches) != 1:
        stop('funzione inattesa: ' + signature)
    start = matches[0].start()
    end = re.search(r'(?m)^}', s[matches[0].end():])
    if end is None:
        stop('fine funzione non trovata: ' + signature)
    return start, matches[0].end() + end.end()

def change(signature, body):
    global s
    start, end = function_span(signature)
    s = s[:start] + signature + '\n{\n' + body.rstrip() + '\n}' + s[end:]

def remove(signature, prototype_pattern):
    global s
    start, end = function_span(signature)
    s = s[:start] + s[end:]
    if len(re.findall(prototype_pattern, s)) != 1:
        stop('dichiarazione inattesa: ' + signature)
    s = re.sub(prototype_pattern, '', s)

if '// FAN_CLUB_BATTLES_ONLY_V1' in s:
    stop('modifica gia applicata')
for token in ('GAME_STAT_FRONT_CITY_FAN_CLUB',
              'TrainerFanClub_RecordLocalBattle',
              'LoadFrontCityFanClub'):
    if token not in s:
        stop('manca la precedente separazione dei club: ' + token)

# Preserve entry points used by existing map scripts and special IDs.
change('static void TryLoseFansFromPlayTime(struct TrainerFanClub *fanClub)',
       '    (void)fanClub; // No fan loss based on play time.')
change('static void TryLoseFansFromPlayTimeAfterLinkBattle(struct TrainerFanClub *fanClub)',
       '    (void)fanClub; // No fan loss based on play time.')
change('static void FrontCityFanClub_UpdateTime(void)',
       '    // Fan membership changes only after local battle outcomes.')

# Old link/counter paths must no longer change membership.
change('static u8 TryGainNewFanFromCounter(struct TrainerFanClub *fanClub, u8 a1)',
       '    (void)a1;\n    return fanClub->timer;')
change('static void UpdateTrainerFansAfterLinkBattle(struct TrainerFanClub *fanClub)',
       '    (void)fanClub; // Local battles are handled by RecordLocalBattle.')

# Initialization never resets existing members or grants extra automatic fans.
change('static void UpdateTrainerFanClubGameClear(struct TrainerFanClub *fanClub)', '''    if (!fanClub->gotInitialFans)
    {
        SetPlayerGotFirstFans(fanClub);
        fanClub->timer = 0;
        FlagClear(FLAG_HIDE_SAFFRON_FAN_CLUB_BLACKBELT);
        FlagClear(FLAG_HIDE_SAFFRON_FAN_CLUB_ROCKER);
        FlagClear(FLAG_HIDE_SAFFRON_FAN_CLUB_WOMAN);
        FlagClear(FLAG_HIDE_SAFFRON_FAN_CLUB_BEAUTY);
        if (VarGet(VAR_MAP_SCENE_SAFFRON_CITY_POKEMON_TRAINER_FAN_CLUB) < 1)
            VarSet(VAR_MAP_SCENE_SAFFRON_CITY_POKEMON_TRAINER_FAN_CLUB, 1);
    }''')

remove('static void SetInitialFansOfPlayer(struct TrainerFanClub *fanClub)',
       r'(?m)^static void SetInitialFansOfPlayer\(struct TrainerFanClub \*\s*\);\s*\n')
remove('static bool8 DidPlayerGetFirstFans(struct TrainerFanClub *fanClub)',
       r'(?m)^static bool8 DidPlayerGetFirstFans\(struct TrainerFanClub \*\s*\);\s*\n')

# The original routine refused to remove the last fan; permit zero fans now.
signature = 'static u8 PlayerLoseRandomTrainerFan(struct TrainerFanClub *fanClub)'
start, end = function_span(signature)
block = s[start:end]
old = 'if (GetNumFansOfPlayerInTrainerFanClub(fanClub) == 1)'
if block.count(old) != 1:
    stop('limite minimo dei fan diverso dal previsto')
s = s[:start] + block.replace(old,
    'if (GetNumFansOfPlayerInTrainerFanClub(fanClub) == 0)') + s[end:]

# Front City: retain its member bitmap, discard the obsolete timer bits.
change('static u32 LoadFrontCityFanClub(void)', '''    u32 data = GetGameStat(GAME_STAT_FRONT_CITY_FAN_CLUB);

    if (!(data & 0x100))
        data = 0x100;
    data &= 0x1FF;
    SetGameStat(GAME_STAT_FRONT_CITY_FAN_CLUB, data);
    return data;''')

change('void TrainerFanClub_RecordLocalBattle(bool8 frontCity, u8 outcome)', '''    struct TrainerFanClub localClub = {0};
    struct TrainerFanClub *fanClub;
    u32 data;

    if (outcome != B_OUTCOME_WON && outcome != B_OUTCOME_LOST)
        return;

    if (frontCity)
    {
        data = LoadFrontCityFanClub();
        localClub.fanFlags = data & 0xFF;
        fanClub = &localClub;
    }
    else
    {
        fanClub = TRAINER_FAN_CLUB;
        UpdateTrainerFanClubGameClear(fanClub);
    }

    if (outcome == B_OUTCOME_WON)
    {
        if (GetNumFansOfPlayerInTrainerFanClub(fanClub) < NUM_TRAINER_FAN_CLUB_MEMBERS)
            PlayerGainRandomTrainerFan(fanClub);
    }
    else if (GetNumFansOfPlayerInTrainerFanClub(fanClub) > 0)
    {
        PlayerLoseRandomTrainerFan(fanClub);
    }

    if (frontCity)
        SetGameStat(GAME_STAT_FRONT_CITY_FAN_CLUB, 0x100 | localClub.fanFlags);''')

if re.search(r'\b(?:SetInitialFansOfPlayer|DidPlayerGetFirstFans)\b', s):
    stop('riferimenti residui da verificare')
s += '\n// FAN_CLUB_BATTLES_ONLY_V1\n'
p.write_text(s)
print('OK: entrambi i club +1 per vittoria / -1 per sconfitta, da 0 a 8; timer disattivato')
