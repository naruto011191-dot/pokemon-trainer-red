@ Johto V4: Route45, geografia; nessuna storia o NPC
Route45_MapScripts::
    map_script MAP_SCRIPT_ON_TRANSITION, Johto_BerryTreeOnTransition
    .byte 0

Route45_EventScript_Kelly::
    trainerbattle_single TRAINER_ROUTE45_KELLY, Route45_Text_KELLYSeen, Route45_Text_KELLYBeaten
    msgbox Route45_Text_KELLYAfter, MSGBOX_AUTOCLOSE
    end

Route45_Text_KELLYSeen:
    .string "The mountain trail put us to the test.\nNow it's your turn!$"

Route45_Text_KELLYBeaten:
    .string "What a strong team!$"

Route45_Text_KELLYAfter:
    .string "I'll try a steeper route next time.$"

Route45_EventScript_Kenji::
    trainerbattle_single TRAINER_ROUTE45_KENJI, Route45_Text_KENJISeen, Route45_Text_ExtraTrainersDefeat
    msgbox Route45_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route45_Text_KENJISeen:
    .string "A steep trail tests your legs.\nA battle tests your resolve.$"

Route45_EventScript_Timothy::
    trainerbattle_single TRAINER_ROUTE45_TIMOTHY, Route45_Text_TIMOTHYSeen, Route45_Text_ExtraTrainersDefeat
    msgbox Route45_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route45_Text_TIMOTHYSeen:
    .string "My team has made this climb\noften. We are ready for more!$"

Route45_EventScript_Quentin::
    trainerbattle_single TRAINER_ROUTE45_QUENTIN, Route45_Text_QUENTINSeen, Route45_Text_ExtraTrainersDefeat
    msgbox Route45_Text_ExtraTrainersAfter, MSGBOX_AUTOCLOSE
    end

Route45_Text_QUENTINSeen:
    .string "I camp here to get a head start\non training. Want to join in?$"

Route45_Text_ExtraTrainersDefeat:
    .string "You got me!$"

Route45_Text_ExtraTrainersAfter:
    .string "Thanks for the battle.$"
