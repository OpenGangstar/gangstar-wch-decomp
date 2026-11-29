/* car-sound-callbacks: its own data at the retail addresses (docs/DATA.md). */
SECTIONS {
    .data_car_sound_callbacks__ZN9CarSounds24s_onOffCrossFadeDurationE 0x004b59d0 : { *car-sound-callbacks.o(.data._ZN9CarSounds24s_onOffCrossFadeDurationE) }
    .data_car_sound_callbacks__ZN9SoundFade11s_fadeGainsE 0x004bc158 (NOLOAD) : { *car-sound-callbacks.o(.bss._ZN9SoundFade11s_fadeGainsE) }
    .data_car_sound_callbacks__ZN9SoundFade14s_nbFadeFramesE 0x004bc15c (NOLOAD) : { *car-sound-callbacks.o(.bss._ZN9SoundFade14s_nbFadeFramesE) }
    .data_car_sound_callbacks__ZN9CarSounds16s_SoundCallbacksE 0x004bc160 (NOLOAD) : { *car-sound-callbacks.o(.bss._ZN9CarSounds16s_SoundCallbacksE) }
    .data_car_sound_callbacks__ZN9CarSounds24s_onOffFadingInitializedE 0x004bc174 (NOLOAD) : { *car-sound-callbacks.o(.bss._ZN9CarSounds24s_onOffFadingInitializedE) }
}
