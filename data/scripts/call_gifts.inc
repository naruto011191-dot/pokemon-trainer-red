@ All Mart postmen use the same saved gift queue.
CallGiftDeliveryman_OnLoad::
	special CallGifts_UpdateVisibility
	end

EventScript_CallGiftDeliveryman::
	lock
	faceplayer
	specialvar VAR_RESULT, CallGifts_Claim
	goto_if_eq VAR_RESULT, CALL_GIFT_EMPTY, CallGiftDeliveryman_Empty
	goto_if_eq VAR_RESULT, CALL_GIFT_BAG_FULL, CallGiftDeliveryman_BagFull
	msgbox CallGiftDeliveryman_Text_Gift, MSGBOX_DEFAULT
	@ Claim already added one item. Only show the standard receipt.
	copyvar VAR_0x8006, VAR_0x8000
	setvar VAR_0x8001, 1
	setvar VAR_0x8007, TRUE
	call EventScript_ObtainItemMessage
	goto_if_unset FLAG_HIDE_CALL_GIFT_DELIVERYMAN, CallGiftDeliveryman_Done
	removeobject VAR_LAST_TALKED
CallGiftDeliveryman_Done:
	release
	end

CallGiftDeliveryman_Empty:
	msgbox CallGiftDeliveryman_Text_Empty, MSGBOX_DEFAULT
	release
	end

CallGiftDeliveryman_BagFull:
	msgbox CallGiftDeliveryman_Text_BagFull, MSGBOX_DEFAULT
	release
	end

CallGiftDeliveryman_Text_Gift:
	.string "A friend sent you a gift!\n"
	.string "Here you are!$"

CallGiftDeliveryman_Text_Empty:
	.string "No gifts for you right now.\n"
	.string "Keep in touch with your friends!$"

CallGiftDeliveryman_Text_BagFull:
	.string "Your BAG is full.\n"
	.string "I'll keep your gift safe!$"
