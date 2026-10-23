# Trainer Red — PokéNav Radio

Adapted from PokemonHnS-Development/pokehns-expansion, commit
167aa6d537b109bb229c231ddce4616974c4da71.

Credit Pokémon Heart & Soul / PokemonHnS-Development, RHH's pokeemerald-expansion,
pret, and the upstream art/audio contributors. The radio UI, program text,
HGSS MIDI arrangements, and HGSS instrument/sample sources come from that donor.
Refer to the upstream project's full credits before distributing a release.

## Controls

PokéNav → RADIO. Hold Left/Right to tune; B returns to the main menu.
The selected broadcast continues outdoors, pauses for normal indoor music,
and resumes outdoors. Tune to an empty frequency and leave RADIO to switch it off.
Tuning is remembered for the current session; no save-format change is made.

Frequencies use the donor's dial scale (0–63):

- 5: Hoenn Sound
- 13: Oak's Pokémon Talk / morning Pokédex Show
- 22: Pokémon Music (March/Lullaby by weekday)
- 25: Lucky Channel
- 32: Buena's Password
- 41: Unown signal, only in Tanoby Ruins
- 50: Places and People
- 57: Let's All Sing
- 61: Poké Flute
- 63: Team Rocket broadcast (manual tuning only)

Wild Pokémon reports use Kanto routes, and trainer reports use FireRed rematch
trainer IDs. Daily numbers/passwords are computed from the trainer ID and RTC day.

This implementation supplies broadcasts and music. It does not add a prize NPC,
lottery rewards, Buena's reward counter, encounter-rate effects, or a Snorlax
wake-up event. Existing VS Seeker/rematch and conversation code is not modified.

## Audio

12 donor radio MIDI files are added with IDs 610–621. Existing song IDs remain
unchanged. A namespaced bank contains the donor's required instrument, key-split,
and sample dependencies; it does not replace the game's existing instruments.
