#include "global.h"
#include "constants/game_stat.h"
#include "overworld.h"
#include "battle.h"
#include "battle_setup.h"
#include "event_data.h"
#include "field_message_box.h"
#include "random.h"
#include "title_defense.h"
#include "constants/battle_setup.h"
#include "constants/event_objects.h"
#include "constants/opponents_frlg.h"
#include "constants/vars.h"

// Pack the retry flag into the existing saved challenger ID.
#define TITLE_DEFENSE_RETRY_FLAG (1 << 15)
#define TITLE_DEFENSE_TRAINER_ID_MASK (TITLE_DEFENSE_RETRY_FLAG - 1)

static u8 sFanClubBattleKind;

struct TitleDefenseChallenger
{
    u16 trainerId;
    u16 objectGfxId;
    const u8 *introText;
    const u8 *defeatText;
    const u8 *farewellText;
};

static const u8 sText_AdrianIntro[] = _("ADRIAN: Defend your title!$");
static const u8 sText_AdrianDefeat[] = _("ADRIAN: Defend your title!$");
static const u8 sText_AdrianFarewell[] = _("ADRIAN: Defend your title!$");
static const u8 sText_NaomiIntro[] = _("NAOMI: Defend your title!$");
static const u8 sText_NaomiDefeat[] = _("NAOMI: Defend your title!$");
static const u8 sText_NaomiFarewell[] = _("NAOMI: Defend your title!$");
static const u8 sText_EliasIntro[] = _("ELIAS: Defend your title!$");
static const u8 sText_EliasDefeat[] = _("ELIAS: Defend your title!$");
static const u8 sText_EliasFarewell[] = _("ELIAS: Defend your title!$");
static const u8 sText_KenjiIntro[] = _("KENJI: Defend your title!$");
static const u8 sText_KenjiDefeat[] = _("KENJI: Defend your title!$");
static const u8 sText_KenjiFarewell[] = _("KENJI: Defend your title!$");
static const u8 sText_VictorIntro[] = _("VICTOR: Defend your title!$");
static const u8 sText_VictorDefeat[] = _("VICTOR: Defend your title!$");
static const u8 sText_VictorFarewell[] = _("VICTOR: Defend your title!$");
static const u8 sText_ArthurIntro[] = _("ARTHUR: Defend your title!$");
static const u8 sText_ArthurDefeat[] = _("ARTHUR: Defend your title!$");
static const u8 sText_ArthurFarewell[] = _("ARTHUR: Defend your title!$");
static const u8 sText_MayaIntro[] = _("MAYA: Defend your title!$");
static const u8 sText_MayaDefeat[] = _("MAYA: Defend your title!$");
static const u8 sText_MayaFarewell[] = _("MAYA: Defend your title!$");
static const u8 sText_IrisIntro[] = _("IRIS: Defend your title!$");
static const u8 sText_IrisDefeat[] = _("IRIS: Defend your title!$");
static const u8 sText_IrisFarewell[] = _("IRIS: Defend your title!$");
static const u8 sText_OrionIntro[] = _("ORION: Defend your title!$");
static const u8 sText_OrionDefeat[] = _("ORION: Defend your title!$");
static const u8 sText_OrionFarewell[] = _("ORION: Defend your title!$");
static const u8 sText_SeleneIntro[] = _("SELENE: Defend your title!$");
static const u8 sText_SeleneDefeat[] = _("SELENE: Defend your title!$");
static const u8 sText_SeleneFarewell[] = _("SELENE: Defend your title!$");
static const u8 sText_CassianIntro[] = _("CASSIAN: Defend your title!$");
static const u8 sText_CassianDefeat[] = _("CASSIAN: Defend your title!$");
static const u8 sText_CassianFarewell[] = _("CASSIAN: Defend your title!$");
static const u8 sText_NovaIntro[] = _("NOVA: Defend your title!$");
static const u8 sText_NovaDefeat[] = _("NOVA: Defend your title!$");
static const u8 sText_NovaFarewell[] = _("NOVA: Defend your title!$");


static const u8 sText_HexManiacIntro[] = _("LEAH: Defend your title!$");
static const u8 sText_HexManiacDefeat[] = _("LEAH: Defend your title!$");
static const u8 sText_HexManiacFarewell[] = _("LEAH: Defend your title!$");

static const u8 sText_NinjaBoyIntro[] = _("YASU: Defend your title!$");
static const u8 sText_NinjaBoyDefeat[] = _("YASU: Defend your title!$");
static const u8 sText_NinjaBoyFarewell[] = _("YASU: Defend your title!$");

static const u8 sText_DragonTamerIntro[] = _("NICOLAS: Defend your title!$");
static const u8 sText_DragonTamerDefeat[] = _("NICOLAS: Defend your title!$");
static const u8 sText_DragonTamerFarewell[] = _("NICOLAS: Defend your title!$");

static const u8 sText_TriathleteIntro[] = _("DYLAN: Defend your title!$");
static const u8 sText_TriathleteDefeat[] = _("DYLAN: Defend your title!$");
static const u8 sText_TriathleteFarewell[] = _("DYLAN: Defend your title!$");

static const u8 sText_AnabelIntro[] = _("ANABEL: Defend your title!$");
static const u8 sText_AnabelDefeat[] = _("ANABEL: Defend your title!$");
static const u8 sText_AnabelFarewell[] = _("ANABEL: Defend your title!$");

static const u8 sText_TuckerIntro[] = _("TUCKER: Defend your title!$");
static const u8 sText_TuckerDefeat[] = _("TUCKER: Defend your title!$");
static const u8 sText_TuckerFarewell[] = _("TUCKER: Defend your title!$");

static const u8 sText_SpenserIntro[] = _("SPENSER: Defend your title!$");
static const u8 sText_SpenserDefeat[] = _("SPENSER: Defend your title!$");
static const u8 sText_SpenserFarewell[] = _("SPENSER: Defend your title!$");

static const u8 sText_GretaIntro[] = _("GRETA: Defend your title!$");
static const u8 sText_GretaDefeat[] = _("GRETA: Defend your title!$");
static const u8 sText_GretaFarewell[] = _("GRETA: Defend your title!$");

static const u8 sText_NolandIntro[] = _("NOLAND: Defend your title!$");
static const u8 sText_NolandDefeat[] = _("NOLAND: Defend your title!$");
static const u8 sText_NolandFarewell[] = _("NOLAND: Defend your title!$");

static const u8 sText_LucyIntro[] = _("LUCY: Defend your title!$");
static const u8 sText_LucyDefeat[] = _("LUCY: Defend your title!$");
static const u8 sText_LucyFarewell[] = _("LUCY: Defend your title!$");

static const u8 sText_BrandonIntro[] = _("BRANDON: Defend your title!$");
static const u8 sText_BrandonDefeat[] = _("BRANDON: Defend your title!$");
static const u8 sText_BrandonFarewell[] = _("BRANDON: Defend your title!$");

static const u8 sText_StevenIntro[] = _("STEVEN: Defend your title!$");
static const u8 sText_StevenDefeat[] = _("STEVEN: Defend your title!$");
static const u8 sText_StevenFarewell[] = _("STEVEN: Defend your title!$");

static const u8 sText_WallaceIntro[] = _("WALLACE: Defend your title!$");
static const u8 sText_WallaceDefeat[] = _("WALLACE: Defend your title!$");
static const u8 sText_WallaceFarewell[] = _("WALLACE: Defend your title!$");

static const u8 sText_NormanIntro[] = _("NORMAN: Defend your title!$");
static const u8 sText_NormanDefeat[] = _("NORMAN: Defend your title!$");
static const u8 sText_NormanFarewell[] = _("NORMAN: Defend your title!$");

static const u8 sText_BrawlyIntro[] = _("BRAWLY: Defend your title!$");
static const u8 sText_BrawlyDefeat[] = _("BRAWLY: Defend your title!$");
static const u8 sText_BrawlyFarewell[] = _("BRAWLY: Defend your title!$");
static const struct TitleDefenseChallenger sTitleDefenseNormalChallengers[] =
{
    { TRAINER_TITLE_DEFENSE_ADRIAN, OBJ_EVENT_GFX_COOLTRAINER_M, sText_AdrianIntro, sText_AdrianDefeat, sText_AdrianFarewell },
    { TRAINER_TITLE_DEFENSE_NAOMI, OBJ_EVENT_GFX_COOLTRAINER_F, sText_NaomiIntro, sText_NaomiDefeat, sText_NaomiFarewell },
    { TRAINER_TITLE_DEFENSE_ELIAS, OBJ_EVENT_GFX_PSYCHIC_M, sText_EliasIntro, sText_EliasDefeat, sText_EliasFarewell },
    { TRAINER_TITLE_DEFENSE_KENJI, OBJ_EVENT_GFX_BLACK_BELT_FRLG, sText_KenjiIntro, sText_KenjiDefeat, sText_KenjiFarewell },
    { TRAINER_TITLE_DEFENSE_VICTOR, OBJ_EVENT_GFX_SCIENTIST, sText_VictorIntro, sText_VictorDefeat, sText_VictorFarewell },
    { TRAINER_TITLE_DEFENSE_ARTHUR, OBJ_EVENT_GFX_GENTLEMAN_FRLG, sText_ArthurIntro, sText_ArthurDefeat, sText_ArthurFarewell },
    { TRAINER_TITLE_DEFENSE_MAYA, OBJ_EVENT_GFX_CRUSH_GIRL, sText_MayaIntro, sText_MayaDefeat, sText_MayaFarewell },
    { TRAINER_TITLE_DEFENSE_IRIS, OBJ_EVENT_GFX_COOLTRAINER_F, sText_IrisIntro, sText_IrisDefeat, sText_IrisFarewell },

    { TRAINER_TITLE_DEFENSE_HEX_MANIAC, OBJ_EVENT_GFX_HEX_MANIAC, sText_HexManiacIntro, sText_HexManiacDefeat, sText_HexManiacFarewell },
    { TRAINER_TITLE_DEFENSE_NINJA_BOY, OBJ_EVENT_GFX_NINJA_BOY, sText_NinjaBoyIntro, sText_NinjaBoyDefeat, sText_NinjaBoyFarewell },
    { TRAINER_TITLE_DEFENSE_DRAGON_TAMER, OBJ_EVENT_GFX_MAN_3, sText_DragonTamerIntro, sText_DragonTamerDefeat, sText_DragonTamerFarewell },
    { TRAINER_TITLE_DEFENSE_TRIATHLETE, OBJ_EVENT_GFX_RUNNING_TRIATHLETE_M, sText_TriathleteIntro, sText_TriathleteDefeat, sText_TriathleteFarewell },
    { TRAINER_TITLE_DEFENSE_ANABEL, OBJ_EVENT_GFX_ANABEL, sText_AnabelIntro, sText_AnabelDefeat, sText_AnabelFarewell },
    { TRAINER_TITLE_DEFENSE_TUCKER, OBJ_EVENT_GFX_TUCKER, sText_TuckerIntro, sText_TuckerDefeat, sText_TuckerFarewell },
    { TRAINER_TITLE_DEFENSE_SPENSER, OBJ_EVENT_GFX_SPENSER, sText_SpenserIntro, sText_SpenserDefeat, sText_SpenserFarewell },
    { TRAINER_TITLE_DEFENSE_GRETA, OBJ_EVENT_GFX_GRETA, sText_GretaIntro, sText_GretaDefeat, sText_GretaFarewell },
    { TRAINER_TITLE_DEFENSE_NOLAND, OBJ_EVENT_GFX_NOLAND, sText_NolandIntro, sText_NolandDefeat, sText_NolandFarewell },
    { TRAINER_TITLE_DEFENSE_LUCY, OBJ_EVENT_GFX_LUCY, sText_LucyIntro, sText_LucyDefeat, sText_LucyFarewell },
    { TRAINER_TITLE_DEFENSE_BRANDON, OBJ_EVENT_GFX_BRANDON, sText_BrandonIntro, sText_BrandonDefeat, sText_BrandonFarewell },
};

static const struct TitleDefenseChallenger sTitleDefenseHardChallengers[] =
{
    { TRAINER_TITLE_DEFENSE_ORION, OBJ_EVENT_GFX_COOLTRAINER_M, sText_OrionIntro, sText_OrionDefeat, sText_OrionFarewell },
    { TRAINER_TITLE_DEFENSE_SELENE, OBJ_EVENT_GFX_COOLTRAINER_F, sText_SeleneIntro, sText_SeleneDefeat, sText_SeleneFarewell },
    { TRAINER_TITLE_DEFENSE_CASSIAN, OBJ_EVENT_GFX_PSYCHIC_M, sText_CassianIntro, sText_CassianDefeat, sText_CassianFarewell },
    { TRAINER_TITLE_DEFENSE_NOVA, OBJ_EVENT_GFX_SCIENTIST, sText_NovaIntro, sText_NovaDefeat, sText_NovaFarewell },

    { TRAINER_TITLE_DEFENSE_STEVEN, OBJ_EVENT_GFX_STEVEN, sText_StevenIntro, sText_StevenDefeat, sText_StevenFarewell },
    { TRAINER_TITLE_DEFENSE_WALLACE, OBJ_EVENT_GFX_WALLACE, sText_WallaceIntro, sText_WallaceDefeat, sText_WallaceFarewell },
    { TRAINER_TITLE_DEFENSE_NORMAN, OBJ_EVENT_GFX_NORMAN, sText_NormanIntro, sText_NormanDefeat, sText_NormanFarewell },
    { TRAINER_TITLE_DEFENSE_BRAWLY, OBJ_EVENT_GFX_BRAWLY, sText_BrawlyIntro, sText_BrawlyDefeat, sText_BrawlyFarewell },
};

static const struct TitleDefenseChallenger *GetChallengerByPoolIndex(u32 index)
{
    if (index < ARRAY_COUNT(sTitleDefenseNormalChallengers))
        return &sTitleDefenseNormalChallengers[index];
    index -= ARRAY_COUNT(sTitleDefenseNormalChallengers);
    if (index < ARRAY_COUNT(sTitleDefenseHardChallengers))
        return &sTitleDefenseHardChallengers[index];
    return NULL;
}

static const struct TitleDefenseChallenger *FindChallenger(u16 trainerId)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(sTitleDefenseNormalChallengers); i++)
    {
        if (sTitleDefenseNormalChallengers[i].trainerId == trainerId)
            return &sTitleDefenseNormalChallengers[i];
    }

    for (i = 0; i < ARRAY_COUNT(sTitleDefenseHardChallengers); i++)
    {
        if (sTitleDefenseHardChallengers[i].trainerId == trainerId)
            return &sTitleDefenseHardChallengers[i];
    }

    return NULL;
}

static const struct TitleDefenseChallenger *GetCurrentChallenger(void)
{
    const struct TitleDefenseChallenger *challenger =
        FindChallenger(VarGet(VAR_TITLE_DEFENSE_LAST_CHALLENGER) & TITLE_DEFENSE_TRAINER_ID_MASK);

    if (challenger == NULL)
        challenger = &sTitleDefenseNormalChallengers[0];

    return challenger;
}

void TitleDefense_SelectChallenger(void)
{
    u16 savedChallenger = VarGet(VAR_TITLE_DEFENSE_LAST_CHALLENGER);
    u16 lastTrainerId = savedChallenger & TITLE_DEFENSE_TRAINER_ID_MASK;
    const struct TitleDefenseChallenger *lastChallenger = FindChallenger(lastTrainerId);
    const struct TitleDefenseChallenger *challenger = NULL;
    u32 poolCount = ARRAY_COUNT(sTitleDefenseNormalChallengers);
    u32 selectableCount;
    u32 selectedIndex;
    u32 i;

    if ((savedChallenger & TITLE_DEFENSE_RETRY_FLAG) && lastChallenger != NULL)
    {
        VarSet(VAR_OBJ_GFX_ID_0, lastChallenger->objectGfxId);
        return;
    }

    if (VarGet(VAR_TITLE_DEFENSE_WINS) >= 5)
        poolCount += ARRAY_COUNT(sTitleDefenseHardChallengers);
    selectableCount = poolCount;
    if (lastChallenger != NULL && poolCount > 1)
        selectableCount--;

    selectedIndex = RandomUniform(
        RNG_TITLE_DEFENSE_CHALLENGER,
        0,
        selectableCount - 1
    );

    for (i = 0; i < poolCount; i++)
    {
        const struct TitleDefenseChallenger *candidate = GetChallengerByPoolIndex(i);

        if (candidate->trainerId == lastTrainerId
            && poolCount > 1)
            continue;

        if (selectedIndex == 0)
        {
            challenger = candidate;
            break;
        }

        selectedIndex--;
    }

    if (challenger == NULL)
        challenger = &sTitleDefenseNormalChallengers[0];

    VarSet(
        VAR_TITLE_DEFENSE_LAST_CHALLENGER,
        challenger->trainerId
    );

    VarSet(
        VAR_OBJ_GFX_ID_0,
        challenger->objectGfxId
    );
}

void TitleDefense_ShowIntro(void)
{
    ShowFieldMessage(GetCurrentChallenger()->introText);
}

void TitleDefense_PrepareBattle(void)
{
    const struct TitleDefenseChallenger *challenger =
        GetCurrentChallenger();

    sFanClubBattleKind = 1;

    InitTrainerBattleParameter();

    TRAINER_BATTLE_PARAM.mode =
        TRAINER_BATTLE_SINGLE_NO_INTRO_TEXT;

    TRAINER_BATTLE_PARAM.playMusicA = TRUE;

    TRAINER_BATTLE_PARAM.opponentA =
        challenger->trainerId;

    TRAINER_BATTLE_PARAM.opponentB =
        TRAINER_NONE;

    TRAINER_BATTLE_PARAM.defeatTextA =
        (u8 *)challenger->defeatText;
}

void TitleDefense_ShowFarewell(void)
{
    ShowFieldMessage(GetCurrentChallenger()->farewellText);
}

void TitleDefense_IncrementWins(void)
{
    u16 wins = VarGet(VAR_TITLE_DEFENSE_WINS);

    if (wins != 0xFFFF)
        VarSet(VAR_TITLE_DEFENSE_WINS, wins + 1);
}

static u32 sFrontCityGymSelectedIndex;

void FrontCityGym_SelectChallenger(void)
{
    const struct TitleDefenseChallenger *challenger;

    sFrontCityGymSelectedIndex = RandomUniform(
        RNG_TITLE_DEFENSE_CHALLENGER,
        0,
        ARRAY_COUNT(sTitleDefenseNormalChallengers) - 1
    );

    challenger =
        &sTitleDefenseNormalChallengers[sFrontCityGymSelectedIndex];

    VarSet(VAR_OBJ_GFX_ID_0, challenger->objectGfxId);
}


void FrontCityGym_PrepareBattle(void)
{
    const struct TitleDefenseChallenger *challenger =
        &sTitleDefenseNormalChallengers[sFrontCityGymSelectedIndex];

    sFanClubBattleKind = 2;

    InitTrainerBattleParameter();

    TRAINER_BATTLE_PARAM.mode =
        TRAINER_BATTLE_SINGLE_NO_INTRO_TEXT;

    TRAINER_BATTLE_PARAM.playMusicA = TRUE;
    TRAINER_BATTLE_PARAM.opponentA = challenger->trainerId;
    TRAINER_BATTLE_PARAM.opponentB = TRAINER_NONE;
    TRAINER_BATTLE_PARAM.defeatTextA =
        (u8 *)challenger->defeatText;
}

void TitleDefense_FinishFanClubBattle(void)
{
    u8 kind = sFanClubBattleKind;

    sFanClubBattleKind = 0;
    if (kind == 1)
    {
        u16 trainerId = TRAINER_BATTLE_PARAM.opponentA;

        if (gBattleOutcome == B_OUTCOME_WON)
            VarSet(VAR_TITLE_DEFENSE_LAST_CHALLENGER, trainerId);
        else if (gBattleOutcome == B_OUTCOME_LOST || gBattleOutcome == B_OUTCOME_DREW || gBattleOutcome == B_OUTCOME_FORFEITED)
            VarSet(VAR_TITLE_DEFENSE_LAST_CHALLENGER, trainerId | TITLE_DEFENSE_RETRY_FLAG);
    }

    if (kind != 0)
    {
        TitleDefense_RecordBattleResult(kind == 2, gBattleOutcome);
        TrainerFanClub_RecordLocalBattle(kind == 2, gBattleOutcome);
    }
}

// Independent records: low 16 bits = wins, high 16 bits = losses.
static void InitLocalBattleRecords(void)
{
    if (!FlagGet(FLAG_LOCAL_BATTLE_RECORDS_INITIALIZED))
    {
        // Migrate existing title-defense wins before recording a new result.
        SetGameStat(GAME_STAT_CHAMP_BATTLE_RECORD, VarGet(VAR_TITLE_DEFENSE_WINS));
        SetGameStat(GAME_STAT_GYM_BATTLE_RECORD, 0);
        FlagSet(FLAG_LOCAL_BATTLE_RECORDS_INITIALIZED);
    }
}

u32 TitleDefense_GetBattleRecord(bool8 frontCity)
{
    InitLocalBattleRecords();
    return GetGameStat(frontCity ? GAME_STAT_GYM_BATTLE_RECORD
                                : GAME_STAT_CHAMP_BATTLE_RECORD);
}

void TitleDefense_RecordBattleResult(bool8 frontCity, u8 outcome)
{
    u8 stat;
    u32 data;

    if (outcome != B_OUTCOME_WON && outcome != B_OUTCOME_LOST)
        return;
    InitLocalBattleRecords();
    stat = frontCity ? GAME_STAT_GYM_BATTLE_RECORD : GAME_STAT_CHAMP_BATTLE_RECORD;
    data = GetGameStat(stat);
    if (outcome == B_OUTCOME_WON)
    {
        if ((data & 0xFFFF) != 0xFFFF)
            data++;
    }
    else if ((data >> 16) != 0xFFFF)
    {
        data += 0x10000;
    }
    SetGameStat(stat, data);
}
