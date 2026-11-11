DynamaxDen_MapScripts::
        .byte 0

DynamaxDen_EventScript_Entrance::
        lockall
        special DynamaxDen_CheckAccess
        goto_if_eq VAR_RESULT, FALSE, DynamaxDen_EventScript_Locked
        msgbox DynamaxDen_Text_Enter, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, DynamaxDen_EventScript_Cancel
        closemessage
        special DynamaxDen_ConsumeAccess
        goto_if_eq VAR_RESULT, FALSE, DynamaxDen_EventScript_Locked
        special DynamaxDen_SaveReturnWarp
        clearflag FLAG_TEMP_1
        goto DynamaxDen_EventScript_PickBoss

DynamaxDen_EventScript_WarpIn:
        warp MAP_DYNAMAX_DEN, 255, 4, 5
        waitstate
        releaseall
        end

DynamaxDen_EventScript_Cancel:
        closemessage
        releaseall
        end

DynamaxDen_Text_Enter:
        .string "Strange energy flows from this rock.\n"
        .string "Would you like to enter?$"

@ DYNAMAX_DEN_BOSS_TEST
DynamaxDen_EventScript_TestBoss::
        lockall
        msgbox DynamaxDen_Text_TestBoss, MSGBOX_YESNO
        goto_if_eq VAR_RESULT, NO, DynamaxDen_EventScript_Cancel
        closemessage
        copyvar VAR_0x8004, VAR_OBJ_GFX_ID_1
        goto_if_eq VAR_0x8004, SPECIES_BUTTERFREE, DynamaxDen_EventScript_Battle_BUTTERFREE
        goto_if_eq VAR_0x8004, SPECIES_PIKACHU, DynamaxDen_EventScript_Battle_PIKACHU
        goto_if_eq VAR_0x8004, SPECIES_MEOWTH, DynamaxDen_EventScript_Battle_MEOWTH
        goto_if_eq VAR_0x8004, SPECIES_KINGLER, DynamaxDen_EventScript_Battle_KINGLER
        goto_if_eq VAR_0x8004, SPECIES_EEVEE, DynamaxDen_EventScript_Battle_EEVEE
        goto_if_eq VAR_0x8004, SPECIES_GARBODOR, DynamaxDen_EventScript_Battle_GARBODOR
        goto_if_eq VAR_0x8004, SPECIES_ORBEETLE, DynamaxDen_EventScript_Battle_ORBEETLE
        goto_if_eq VAR_0x8004, SPECIES_DREDNAW, DynamaxDen_EventScript_Battle_DREDNAW
        goto_if_eq VAR_0x8004, SPECIES_COALOSSAL, DynamaxDen_EventScript_Battle_COALOSSAL
        goto_if_eq VAR_0x8004, SPECIES_SANDACONDA, DynamaxDen_EventScript_Battle_SANDACONDA
        goto_if_eq VAR_0x8004, SPECIES_CENTISKORCH, DynamaxDen_EventScript_Battle_CENTISKORCH
        goto_if_eq VAR_0x8004, SPECIES_DURALUDON, DynamaxDen_EventScript_Battle_DURALUDON
        goto_if_eq VAR_0x8004, SPECIES_HAUNTER, DynamaxDen_EventScript_Battle_HAUNTER
        goto_if_eq VAR_0x8004, SPECIES_PINSIR, DynamaxDen_EventScript_Battle_PINSIR
        goto_if_eq VAR_0x8004, SPECIES_HERACROSS, DynamaxDen_EventScript_Battle_HERACROSS
        goto_if_eq VAR_0x8004, SPECIES_MAWILE, DynamaxDen_EventScript_Battle_MAWILE
        goto_if_eq VAR_0x8004, SPECIES_MANECTRIC, DynamaxDen_EventScript_Battle_MANECTRIC
        goto_if_eq VAR_0x8004, SPECIES_ABSOL, DynamaxDen_EventScript_Battle_ABSOL
        goto_if_eq VAR_0x8004, SPECIES_GABITE, DynamaxDen_EventScript_Battle_GABITE
        goto_if_eq VAR_0x8004, SPECIES_SABLEYE, DynamaxDen_EventScript_Battle_SABLEYE
        goto_if_eq VAR_0x8004, SPECIES_TORKOAL, DynamaxDen_EventScript_Battle_TORKOAL
        goto_if_eq VAR_0x8004, SPECIES_LOPUNNY, DynamaxDen_EventScript_Battle_LOPUNNY
        goto_if_eq VAR_0x8004, SPECIES_AUDINO, DynamaxDen_EventScript_Battle_AUDINO
        releaseall
        end

DynamaxDen_Text_TestBoss:
        .string "A powerful presence stirs here.\n"
        .string "Would you like to challenge it?$"

@ DYNAMAX_DEN_RANDOM_POOL
DynamaxDen_EventScript_PickBoss:
        random 23
        goto_if_eq VAR_RESULT, 0, DynamaxDen_EventScript_Pick_BUTTERFREE
        goto_if_eq VAR_RESULT, 1, DynamaxDen_EventScript_Pick_PIKACHU
        goto_if_eq VAR_RESULT, 2, DynamaxDen_EventScript_Pick_MEOWTH
        goto_if_eq VAR_RESULT, 3, DynamaxDen_EventScript_Pick_KINGLER
        goto_if_eq VAR_RESULT, 4, DynamaxDen_EventScript_Pick_EEVEE
        goto_if_eq VAR_RESULT, 5, DynamaxDen_EventScript_Pick_GARBODOR
        goto_if_eq VAR_RESULT, 6, DynamaxDen_EventScript_Pick_ORBEETLE
        goto_if_eq VAR_RESULT, 7, DynamaxDen_EventScript_Pick_DREDNAW
        goto_if_eq VAR_RESULT, 8, DynamaxDen_EventScript_Pick_COALOSSAL
        goto_if_eq VAR_RESULT, 9, DynamaxDen_EventScript_Pick_SANDACONDA
        goto_if_eq VAR_RESULT, 10, DynamaxDen_EventScript_Pick_CENTISKORCH
        goto_if_eq VAR_RESULT, 11, DynamaxDen_EventScript_Pick_DURALUDON
        goto_if_eq VAR_RESULT, 12, DynamaxDen_EventScript_Pick_HAUNTER
        goto_if_eq VAR_RESULT, 13, DynamaxDen_EventScript_Pick_PINSIR
        goto_if_eq VAR_RESULT, 14, DynamaxDen_EventScript_Pick_HERACROSS
        goto_if_eq VAR_RESULT, 15, DynamaxDen_EventScript_Pick_MAWILE
        goto_if_eq VAR_RESULT, 16, DynamaxDen_EventScript_Pick_MANECTRIC
        goto_if_eq VAR_RESULT, 17, DynamaxDen_EventScript_Pick_ABSOL
        goto_if_eq VAR_RESULT, 18, DynamaxDen_EventScript_Pick_GABITE
        goto_if_eq VAR_RESULT, 19, DynamaxDen_EventScript_Pick_SABLEYE
        goto_if_eq VAR_RESULT, 20, DynamaxDen_EventScript_Pick_TORKOAL
        goto_if_eq VAR_RESULT, 21, DynamaxDen_EventScript_Pick_LOPUNNY
        goto_if_eq VAR_RESULT, 22, DynamaxDen_EventScript_Pick_AUDINO
        releaseall
        end

DynamaxDen_EventScript_Pick_BUTTERFREE:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_BUTTERFREE
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_BUTTERFREE + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_BUTTERFREE:
        setwildbattle SPECIES_BUTTERFREE, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_PIKACHU:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_PIKACHU
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_PIKACHU + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_PIKACHU:
        setwildbattle SPECIES_PIKACHU, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_MEOWTH:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_MEOWTH
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_MEOWTH + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_MEOWTH:
        setwildbattle SPECIES_MEOWTH, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_KINGLER:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_KINGLER
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_KINGLER + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_KINGLER:
        setwildbattle SPECIES_KINGLER, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_EEVEE:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_EEVEE
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_EEVEE + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_EEVEE:
        setwildbattle SPECIES_EEVEE, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_GARBODOR:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_GARBODOR
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_GARBODOR + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_GARBODOR:
        setwildbattle SPECIES_GARBODOR, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_ORBEETLE:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_ORBEETLE
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_ORBEETLE + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_ORBEETLE:
        setwildbattle SPECIES_ORBEETLE, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_DREDNAW:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_DREDNAW
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_DREDNAW + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_DREDNAW:
        setwildbattle SPECIES_DREDNAW, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_COALOSSAL:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_COALOSSAL
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_COALOSSAL + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_COALOSSAL:
        setwildbattle SPECIES_COALOSSAL, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_SANDACONDA:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_SANDACONDA
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_SANDACONDA + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_SANDACONDA:
        setwildbattle SPECIES_SANDACONDA, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_CENTISKORCH:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_CENTISKORCH
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_CENTISKORCH + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_CENTISKORCH:
        setwildbattle SPECIES_CENTISKORCH, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_DURALUDON:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_DURALUDON
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_DURALUDON + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_DURALUDON:
        setwildbattle SPECIES_DURALUDON, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_HAUNTER:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_HAUNTER
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_HAUNTER + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_HAUNTER:
        setwildbattle SPECIES_HAUNTER, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_PINSIR:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_PINSIR
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_PINSIR + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_PINSIR:
        setwildbattle SPECIES_PINSIR, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_HERACROSS:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_HERACROSS
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_HERACROSS + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_HERACROSS:
        setwildbattle SPECIES_HERACROSS, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_MAWILE:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_MAWILE
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_MAWILE + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_MAWILE:
        setwildbattle SPECIES_MAWILE, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_MANECTRIC:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_MANECTRIC
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_MANECTRIC + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_MANECTRIC:
        setwildbattle SPECIES_MANECTRIC, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_ABSOL:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_ABSOL
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_ABSOL + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_ABSOL:
        setwildbattle SPECIES_ABSOL, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_GABITE:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_GABITE
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_GABITE + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_GABITE:
        setwildbattle SPECIES_GABITE, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_SABLEYE:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_SABLEYE
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_SABLEYE + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_SABLEYE:
        setwildbattle SPECIES_SABLEYE, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_TORKOAL:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_TORKOAL
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_TORKOAL + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_TORKOAL:
        setwildbattle SPECIES_TORKOAL, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_LOPUNNY:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_LOPUNNY
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_LOPUNNY + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_LOPUNNY:
        setwildbattle SPECIES_LOPUNNY, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_Pick_AUDINO:
        setvar VAR_OBJ_GFX_ID_1, SPECIES_AUDINO
        setvar VAR_OBJ_GFX_ID_0, (SPECIES_AUDINO + OBJ_EVENT_MON), warn=FALSE
        goto DynamaxDen_EventScript_WarpIn

DynamaxDen_EventScript_Battle_AUDINO:
        setwildbattle SPECIES_AUDINO, 60, ITEM_NONE
        goto DynamaxDen_EventScript_RunBattle

DynamaxDen_EventScript_RunBattle:
        dowildbattle
        setflag FLAG_TEMP_1
        removeobject LOCALID_DYNAMAX_DEN_BOSS
        releaseall
        end

DynamaxDen_EventScript_Entrance_0::
        setvar VAR_0x8004, 0
        goto DynamaxDen_EventScript_Entrance


DynamaxDen_EventScript_Entrance_1::
        setvar VAR_0x8004, 1
        goto DynamaxDen_EventScript_Entrance


DynamaxDen_EventScript_Entrance_2::
        setvar VAR_0x8004, 2
        goto DynamaxDen_EventScript_Entrance


DynamaxDen_EventScript_Entrance_3::
        setvar VAR_0x8004, 3
        goto DynamaxDen_EventScript_Entrance


DynamaxDen_EventScript_Entrance_4::
        setvar VAR_0x8004, 4
        goto DynamaxDen_EventScript_Entrance


DynamaxDen_EventScript_Entrance_5::
        setvar VAR_0x8004, 5
        goto DynamaxDen_EventScript_Entrance

DynamaxDen_EventScript_Locked:
        msgbox DynamaxDen_Text_Locked, MSGBOX_DEFAULT
        releaseall
        end

DynamaxDen_Text_Locked:
        .string "The energy here has faded.\n"
        .string "Come back once it has recovered.$"
