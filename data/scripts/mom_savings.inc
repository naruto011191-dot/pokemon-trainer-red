@ HnS Mom savings adapted for Trainer Red.
EventScript_MomGiftCall::
	lockall
	specialvar VAR_RESULT, Mom_PrepareGiftNotice
	goto_if_eq VAR_RESULT, FALSE, MomGiftCall_End
	pokenavcall MomSavings_Text_GiftCall
	waitmessage
	special Mom_ClearGiftNotice
MomGiftCall_End:
	releaseall
	end

EventScript_MomSavingsMenu::
	special Special_MomEnsureInitialized
	specialvar VAR_RESULT, Mom_PrepareGiftNotice
	call_if_eq VAR_RESULT, TRUE, MomSavings_HomeGift
MomSavings_Menu:
	msgbox MomSavings_Text_Menu, MSGBOX_DEFAULT
	dynmultichoice 1, 0, FALSE, 5, 0, DYN_MULTICHOICE_CB_NONE, MomSavings_OptionBalance, MomSavings_OptionDeposit, MomSavings_OptionWithdraw, MomSavings_OptionSaving, MomSavings_OptionExit
	goto_if_eq VAR_RESULT, 0, MomSavings_Balance
	goto_if_eq VAR_RESULT, 1, MomSavings_Deposit
	goto_if_eq VAR_RESULT, 2, MomSavings_Withdraw
	goto_if_eq VAR_RESULT, 3, MomSavings_Saving
	return

MomSavings_HomeGift:
	msgbox MomSavings_Text_HomeGift, MSGBOX_DEFAULT
	special Mom_ClearGiftNotice
	return

MomSavings_Balance:
	special Special_MomGetBalance
	msgbox MomSavings_Text_Balance, MSGBOX_DEFAULT
	goto MomSavings_Menu

MomSavings_Deposit:
	specialvar VAR_RESULT, Mom_CanDeposit
	goto_if_eq VAR_RESULT, FALSE, MomSavings_NoDeposit
	special Special_MomOpenDepositInput
	goto MomSavings_Menu

MomSavings_Withdraw:
	specialvar VAR_RESULT, Mom_CanWithdraw
	goto_if_eq VAR_RESULT, FALSE, MomSavings_NoWithdraw
	special Special_MomOpenWithdrawInput
	goto MomSavings_Menu

MomSavings_NoDeposit:
	msgbox MomSavings_Text_NoDeposit, MSGBOX_DEFAULT
	goto MomSavings_Menu

MomSavings_NoWithdraw:
	msgbox MomSavings_Text_NoWithdraw, MSGBOX_DEFAULT
	goto MomSavings_Menu

MomSavings_Saving:
	special Special_MomIsSavingEnabled
	goto_if_eq VAR_RESULT, TRUE, MomSavings_StopSaving
	msgbox MomSavings_Text_StartSaving, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MomSavings_Menu
	special Special_MomEnableSaving
	msgbox MomSavings_Text_SavingOn, MSGBOX_DEFAULT
	goto MomSavings_Menu

MomSavings_StopSaving:
	msgbox MomSavings_Text_StopSaving, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MomSavings_Menu
	special Special_MomDisableSaving
	msgbox MomSavings_Text_SavingOff, MSGBOX_DEFAULT
	goto MomSavings_Menu

MomSavings_OptionBalance:
	.string "CHECK SAVINGS$"
MomSavings_OptionDeposit:
	.string "DEPOSIT$"
MomSavings_OptionWithdraw:
	.string "WITHDRAW$"
MomSavings_OptionSaving:
	.string "SAVING$"
MomSavings_OptionExit:
	.string "EXIT$"
MomSavings_Text_Menu:
	.string "MOM: How can I help you?$"
MomSavings_Text_Balance:
	.string "MOM: I've saved {STR_VAR_1} for you.\n"
	.string "Come back whenever you need it!$"
MomSavings_Text_NoDeposit:
	.string "MOM: You can't deposit right now.\n"
	.string "Check your money and my balance.$"
MomSavings_Text_NoWithdraw:
	.string "MOM: You can't withdraw right now.\n"
	.string "Check your money and my balance.$"
MomSavings_Text_StartSaving:
	.string "MOM: Shall I save extra money\n"
	.string "when you win trainer battles?$"
MomSavings_Text_StopSaving:
	.string "MOM: Should I stop saving money\n"
	.string "from your trainer battles?$"
MomSavings_Text_SavingOn:
	.string "MOM: I'll save an extra 25% of\n"
	.string "your prizes. You keep your share!\p"
	.string "I may buy you useful things.\n"
	.string "You can find them in your PC!$"
MomSavings_Text_SavingOff:
	.string "MOM: Okay, I'll stop saving.\n"
	.string "Your savings are still here!$"
MomSavings_Text_GiftCall:
	.string "MOM: Hi, {PLAYER}!\n"
	.string "I bought {STR_VAR_1} for you!\p"
	.string "It's waiting in storage.\n"
	.string "Take care of yourself!$"
MomSavings_Text_HomeGift:
	.string "MOM: I bought {STR_VAR_1} for you!\n"
	.string "It's waiting in storage.$"
