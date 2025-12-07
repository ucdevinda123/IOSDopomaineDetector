//
//  DDJailbreakDetector.h
//  DopomaineDetectApp
//
//  Created by Chinthaka Devinda on 3/12/25.
//

// DDJailbreakDetector.h

#ifndef DDJailbreakDetector_h
#define DDJailbreakDetector_h

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/// Returns true if a Dopamine/RootHide-style hide-jailbreak hook
/// (systemhook.dylib / roothideinit / similar) is detected in the
/// current process' loaded images.
bool dd_is_dopamine_hidejailbreak_present(void);

#ifdef __cplusplus
}
#endif

#endif /* DDJailbreakDetector_h */

