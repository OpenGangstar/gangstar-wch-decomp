/* app-android: its own data at the retail addresses (docs/DATA.md). */
SECTIONS {
    .data_app_android_sWindowWidth 0x004b538c : { *app-android.o(.data.sWindowWidth) }
    .data_app_android_sWindowHeight 0x004b5390 : { *app-android.o(.data.sWindowHeight) }
    .data_app_android_gAppAlive 0x004b65e8 (NOLOAD) : { *app-android.o(.bss.gAppAlive) }
    .data_app_android_isResume 0x004b65ec (NOLOAD) : { *app-android.o(.bss.isResume) }
    .data_app_android_mEnv 0x004b65f0 (NOLOAD) : { *app-android.o(.bss.mEnv) }
}
