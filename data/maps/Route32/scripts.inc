@ Johto V4: Route32, geografia; nessuna storia o NPC
Route32_MapScripts::
    .byte 0

Route32_EventScript_FisherJustin::
    trainerbattle_single TRAINER_ROUTE32_JUSTIN, Route32_Text_JUSTINSeen, Route32_Text_ExtraTrainersDefeat
    msgbox Route32_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route32_Text_JUSTINSeen:
    .string "Four good catches and one great\nspot to battle. Are you ready?$"

Route32_EventScript_YoungsterAlbert::
    trainerbattle_single TRAINER_ROUTE32_ALBERT, Route32_Text_ALBERTSeen, Route32_Text_ExtraTrainersDefeat
    msgbox Route32_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route32_Text_ALBERTSeen:
    .string "I have been practicing with my\nteam. Want to see how we do?$"

Route32_EventScript_FisherHenry::
    trainerbattle_single TRAINER_ROUTE32_HENRY, Route32_Text_HENRYSeen, Route32_Text_ExtraTrainersDefeat
    msgbox Route32_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route32_Text_HENRYSeen:
    .string "The fish can wait. I would rather\nhave a POKéMON battle!$"

Route32_EventScript_BirdkeeperPeter::
    trainerbattle_single TRAINER_ROUTE32_PETER, Route32_Text_PETERSeen, Route32_Text_ExtraTrainersDefeat
    msgbox Route32_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route32_Text_PETERSeen:
    .string "My birds are used to flying into\nthe wind. Can you slow them down?$"

Route32_Text_ExtraTrainersDefeat:
    .string "You got me!$"

Route32_Text_ExtraTrainersAfter:
    .string "Thanks for the battle.$"
