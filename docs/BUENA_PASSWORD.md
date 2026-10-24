# Trainer Red: Buena's daily password desk

Listen to BUENA'S PASSWORD at dial 32 until the password itself appears.
Talk to the right-hand clerk at Celadon Department Store 1F (7,10).
Choose the word from three options. A wrong answer or B does not consume a prize.
A correct answer grants one daily item from this equally sized pool:
X Attack, X Defense, X Sp. Atk, X Sp. Def, X Speed, X Accuracy, Dire Hit, Guard Spec.

The prize is deterministic pseudorandom per trainer/day. Reopening menus or a full
Bag cannot reroll it. If the Bag is full, the correct answer remains valid for
that day. The prize is marked claimed only after AddBagItem succeeds. The normal
item-obtained message is then displayed without adding the item a second time.
Daily eligibility is saved with the ordinary game save. No save layout change.

The radio and clerk share the existing trainer-ID/RTC-day password algorithm.
RTC data is refreshed before date checks. The show restarts if midnight passes
while it is open; an old quiz cannot award a new day's prize.

Audit: 0x208..0x219 in flags_frlg.h were unused placeholder flags in the supplied
source. They are now named FLAG_BUENA_DAILY_BIT_00..17. Bits 0..15 store the full
RTC day, bits 16..17 store unheard/heard/verified/claimed. No event vars were
allocated: 0x40F9 and 0x40FA are already used indirectly by DexNav configuration.
Other pre-existing flag values and special table IDs retain their numbers.
