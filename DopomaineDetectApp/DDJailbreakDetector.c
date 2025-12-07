//
//  DDJailbreakDetector.c
//  DopomaineDetectApp
//
//  Created by Chinthaka Devinda on 3/12/25.
//

#include "DDJailbreakDetector.h"


// DDJailbreakDetector.c

#include <mach-o/dyld.h>
#include <string.h>
#include <stddef.h>

static bool dd_ci_contains(const char *haystack, const char *needle) {
    if (!haystack || !needle) return false;
    size_t hlen = strlen(haystack);
    size_t nlen = strlen(needle);
    if (nlen == 0 || nlen > hlen) return false;

    for (size_t i = 0; i <= hlen - nlen; i++) {
        size_t j = 0;
        while (j < nlen) {
            unsigned char c1 = (unsigned char)haystack[i + j];
            unsigned char c2 = (unsigned char)needle[j];

            // ASCII-only tolower, locale-independent
            if (c1 >= 'A' && c1 <= 'Z') c1 = (unsigned char)(c1 - 'A' + 'a');
            if (c2 >= 'A' && c2 <= 'Z') c2 = (unsigned char)(c2 - 'A' + 'a');

            if (c1 != c2) break;
            j++;
        }
        if (j == nlen) return true;
    }
    return false;
}

bool dd_is_dopamine_hidejailbreak_present(void) {
    // Minimal, focused list to reduce false positives.
    // Names are based on Dopamine/RootHide and general research about
    // jailbreak-detection-bypass hooks. [web:28][web:33][web:58]
    static const char *const suspiciousLibs[] = {
        "systemhook.dylib",    // Dopamine Hide Jailbreak hook. [web:28]
        "roothideinit.dylib",  // RootHide init. [web:9]
        "roothide",            // Any roothide component. [web:9][web:47]
        "dopamine",            // Dopamine-specific loaders/paths. [web:13]
        "ellekit",             // Common injector with Dopamine. [web:9]
        "tweakinject",         // Generic tweak loader. [web:28]
        "substrate",           // Substrate/Substitute. [web:28]
        "frida"                // Frida gadget/agent. [web:28][web:60]
    };
    static const size_t suspiciousCount =
        sizeof(suspiciousLibs) / sizeof(suspiciousLibs[0]);

    uint32_t imageCount = _dyld_image_count();
    if (imageCount == 0) {
        // Very early, no images enumerated yet -> treat as "no evidence".
        return false;
    }

    for (uint32_t i = 0; i < imageCount; i++) {
        const char *imageName = _dyld_get_image_name(i);
        if (!imageName) continue;

        // Fast path: skip obviously safe system locations to save work.
        // Most jailbreak/RootHide libs live under /usr/lib, /var/jb, etc. [web:28][web:31]
        // If you want maximum sensitivity, you can drop this check.
        if (strncmp(imageName, "/System/Library/", 16) == 0 ||
            strncmp(imageName, "/usr/lib/system/", 16) == 0) {
            continue;
        }

        for (size_t j = 0; j < suspiciousCount; j++) {
            if (dd_ci_contains(imageName, suspiciousLibs[j])) {
                // At this point we have very strong evidence that a jailbreak
                // hide/detection-bypass hook is present in our process.
                return true;
            }
        }
    }

    return false;
}
