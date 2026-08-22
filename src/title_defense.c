#include "global.h"
#include "battle_setup.h"
#include "event_data.h"
#include "field_message_box.h"
#include "random.h"
#include "title_defense.h"
#include "constants/battle_setup.h"
#include "constants/event_objects.h"
#include "constants/opponents_frlg.h"
#include "constants/vars.h"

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
};

static const struct TitleDefenseChallenger sTitleDefenseHardChallengers[] =
{
    { TRAINER_TITLE_DEFENSE_ORION, OBJ_EVENT_GFX_COOLTRAINER_M, sText_OrionIntro, sText_OrionDefeat, sText_OrionFarewell },
    { TRAINER_TITLE_DEFENSE_SELENE, OBJ_EVENT_GFX_COOLTRAINER_F, sText_SeleneIntro, sText_SeleneDefeat, sText_SeleneFarewell },
    { TRAINER_TITLE_DEFENSE_CASSIAN, OBJ_EVENT_GFX_PSYCHIC_M, sText_CassianIntro, sText_CassianDefeat, sText_CassianFarewell },
    { TRAINER_TITLE_DEFENSE_NOVA, OBJ_EVENT_GFX_SCIENTIST, sText_NovaIntro, sText_NovaDefeat, sText_NovaFarewell },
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
        FindChallenger(VarGet(VAR_TITLE_DEFENSE_LAST_CHALLENGER));

    if (challenger == NULL)
        challenger = &sTitleDefenseNormalChallengers[0];

    return challenger;
}

void TitleDefense_SelectChallenger(void)
{
    const struct TitleDefenseChallenger *challenger = NULL;
    u16 lastTrainerId = VarGet(VAR_TITLE_DEFENSE_LAST_CHALLENGER);
    u32 poolCount = ARRAY_COUNT(sTitleDefenseNormalChallengers);
    u32 selectableCount;
    u32 selectedIndex;
    u32 i;

    if (VarGet(VAR_TITLE_DEFENSE_WINS) >= 5)
        poolCount += ARRAY_COUNT(sTitleDefenseHardChallengers);
    selectableCount = poolCount;
    if (FindChallenger(lastTrainerId) != NULL && poolCount > 1)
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
