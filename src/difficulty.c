#include "global.h"
#include "data.h"
#include "event_data.h"
#include "script.h"
#include "difficulty.h"

enum DifficultyLevel GetCurrentDifficultyLevel(void)
{
    return DIFFICULTY_NORMAL;
}

void SetCurrentDifficultyLevel(enum DifficultyLevel desiredDifficulty)
{
    // Difficulty levels have been removed.
    (void)desiredDifficulty;
}

enum DifficultyLevel GetBattlePartnerDifficultyLevel(u16 partnerId)
{
    (void)partnerId;
    return DIFFICULTY_NORMAL;
}

enum DifficultyLevel GetTrainerDifficultyLevel(u16 trainerId)
{
    (void)trainerId;
    return DIFFICULTY_NORMAL;
}

void Script_IncreaseDifficulty(void)
{
    // Difficulty levels have been removed.
}

void Script_DecreaseDifficulty(void)
{
    // Difficulty levels have been removed.
}

void Script_GetDifficulty(void)
{
    Script_RequestEffects(SCREFF_V1);
    gSpecialVar_Result = DIFFICULTY_NORMAL;
}

void Script_SetDifficulty(struct ScriptContext *ctx)
{
    (void)ScriptReadByte(ctx);
    Script_RequestEffects(SCREFF_V1);
}
