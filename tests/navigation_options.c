/* Layout derived from the documented NavDialogOptions fields and two-byte
   packing. Compile as C and C++ with generated headers for both targets. */
#include <Navigation.h>
#include <stddef.h>

#define CHECK(name, expression) typedef char name[(expression) ? 1 : -1]
CHECK(options_size, sizeof(NavDialogOptions) == 2048);
CHECK(options_flags, offsetof(NavDialogOptions, dialogOptionFlags) == 2);
CHECK(options_location, offsetof(NavDialogOptions, location) == 6);
CHECK(options_client, offsetof(NavDialogOptions, clientName) == 10);
CHECK(options_preference, offsetof(NavDialogOptions, preferenceKey) == 1546);
CHECK(options_popup, offsetof(NavDialogOptions, popupExtension) == 1550);
CHECK(options_reserved, offsetof(NavDialogOptions, reserved) == 1554);
CHECK(no_popup, kNavNoTypePopup == 1);
CHECK(no_translation, kNavDontAutoTranslate == 2);
CHECK(no_translation_menu, kNavDontAddTranslateItems == 4);
CHECK(previews, kNavAllowPreviews == 64);
CHECK(multiple_files, kNavAllowMultipleFiles == 128);

/* Exercise the generated declaration and retain a symbol reference. */
OSErr navigation_options_initialize(NavDialogOptions *options)
{
    return NavGetDefaultDialogOptions(options);
}

/* Optional guest probe: zero means initialization succeeded and guard bytes
   outside the documented record survived. It does not exercise open/save. */
int navigation_options_probe(void)
{
    struct GuardedOptions {
        unsigned char before[16];
        NavDialogOptions options;
        unsigned char after[16];
    } guarded;
    unsigned int i;
    OSErr error;
    for (i = 0; i < sizeof(guarded); ++i)
        ((unsigned char *)&guarded)[i] = 0xA5;
    error = navigation_options_initialize(&guarded.options);
    if (error != 0)
        return error;
    /* A successful no-op must not pass: the initializer writes the version.
       Its expected value comes from the existing MIT definition. */
    if (guarded.options.version != kNavDialogOptionsVersion)
        return 2;
    for (i = 0; i < 16; ++i)
        if (guarded.before[i] != 0xA5 || guarded.after[i] != 0xA5)
            return 1;
    return 0;
}
