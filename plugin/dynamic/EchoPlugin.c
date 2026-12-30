/*
 * A complete dynamic Srishti plugin, built as a standalone shared library.
 *
 * SPDX-License-Identifier: MIT
 * Copyright (c) 2026 SrishtiCpp
 */

/*
 * This is what a real dynamic plugin looks like. Note what is *not* here:
 *
 *   - no Srishti header other than the published C ABI,
 *   - no link against any Srishti library,
 *   - no C++ at all, so no exceptions, no RTTI, and no standard-library types
 *     cross the boundary.
 *
 * That is the whole point: this file could be compiled by a different compiler,
 * with a different standard library, in a different repository, and the host
 * would still load it.
 */

/*
 * This file IS the plugin implementation, so it says so itself: on Windows the
 * entry points are exported only while SRISHTI_PLUGIN_EXPORTS is defined, and
 * the one-line `cl /LD` build beside DynamicHostDemo.cpp passes no -D. Without
 * this the DLL loads and exports nothing ("Missing plugin library symbol").
 * Guarded because the examples CMake project defines it on the command line.
 */
#ifndef SRISHTI_PLUGIN_EXPORTS
#  define SRISHTI_PLUGIN_EXPORTS 1
#endif

#include "com/srishticpp/plugin/SrishtiPluginAbi.h"

#include <stddef.h>
#include <string.h>

/* ------------------------------------------------------------------------- */
/* Descriptor                                                                 */
/* ------------------------------------------------------------------------- */

static const char *const ECHO_CAPABILITIES[] = {
   "workflow-step"
};

static const SrishtiPluginDescriptor ECHO_DESCRIPTOR = {
   SRISHTI_PLUGIN_ABI_VERSION,
   "echo-plugin",
   "1.0.0",
   1,
   "Echo Plugin",
   "Srishti",
   "Contributes a workflow step that echoes a greeting",
   SRISHTI_PLUGIN_FRAMEWORK_VERSION,
   SRISHTI_PLUGIN_ARCHITECTURE,
   NULL,
   0,
   ECHO_CAPABILITIES,
   1
};

/* ------------------------------------------------------------------------- */
/* State                                                                      */
/* ------------------------------------------------------------------------- */

typedef struct EchoState {
   const SrishtiPluginHostApi *hostApi;
   char                        greeting[64];
   char                        lastError[128];
} EchoState;

static EchoState           gState;
static SrishtiPluginHandle gHandle;

/* ------------------------------------------------------------------------- */
/* The contributed workflow step                                              */
/* ------------------------------------------------------------------------- */

static int echoStep(SrishtiPluginRunContext *runContext, void *userData) {
   EchoState                  *state   = (EchoState *)userData;
   const SrishtiPluginHostApi *hostApi = state->hostApi;
   char                        name[128];
   char                        message[256];
   int                         written;

   written = hostApi->runContextString(runContext, "name", name, (int)sizeof(name));
   if ((written < 0) || (written >= (int)sizeof(name))) {
      hostApi->runContextSetFailure(runContext, "the run needs a short 'name' attribute");
      return SRISHTI_PLUGIN_ERROR;
   }

   message[0] = '\0';
   strncat(message, state->greeting, sizeof(message) - 1);
   strncat(message, ", ", sizeof(message) - strlen(message) - 1);
   strncat(message, name, sizeof(message) - strlen(message) - 1);
   strncat(message, "!", sizeof(message) - strlen(message) - 1);

   hostApi->runContextPutString(runContext, "greeting", message);
   return SRISHTI_PLUGIN_OK;
}

/* ------------------------------------------------------------------------- */
/* Lifecycle                                                                  */
/* ------------------------------------------------------------------------- */

static int echoLoad(void *stateHandle) {
   EchoState *state = (EchoState *)stateHandle;

   state->hostApi->log(state->hostApi->host, SRISHTI_PLUGIN_LOG_INFO,
                       "echo plugin loaded");
   return SRISHTI_PLUGIN_OK;
}

static int echoInitialize(void *stateHandle) {
   EchoState *state = (EchoState *)stateHandle;
   int        written;

   /* Read this plugin's own configuration section; fall back to a default. */
   written = state->hostApi->configString(state->hostApi->host, "greeting",
                                          state->greeting, (int)sizeof(state->greeting));
   if ((written < 0) || (written >= (int)sizeof(state->greeting))) {
      strncpy(state->greeting, "Hello", sizeof(state->greeting) - 1);
      state->greeting[sizeof(state->greeting) - 1] = '\0';
   }

   if (state->hostApi->registerWorkflowStep(state->hostApi->host, "echo",
                                            echoStep, NULL, state) != SRISHTI_PLUGIN_OK) {
      strncpy(state->lastError, "could not register the 'echo' workflow step",
              sizeof(state->lastError) - 1);
      return SRISHTI_PLUGIN_ERROR;
   }
   return SRISHTI_PLUGIN_OK;
}

static int echoStart(void *stateHandle) {
   EchoState *state = (EchoState *)stateHandle;

   state->hostApi->publishEvent(state->hostApi->host, "echo.ready",
                                "{\"step\":\"echo\"}");
   return SRISHTI_PLUGIN_OK;
}

static const char *echoLastError(void *stateHandle) {
   EchoState *state = (EchoState *)stateHandle;

   return((state->lastError[0] != '\0') ? state->lastError : NULL);
}

/* ------------------------------------------------------------------------- */
/* Entry points                                                               */
/* ------------------------------------------------------------------------- */

SRISHTI_PLUGIN_EXPORT const SrishtiPluginDescriptor *srishtiPluginDescriptor(void) {
   return &ECHO_DESCRIPTOR;
}

SRISHTI_PLUGIN_EXPORT SrishtiPluginHandle *srishtiCreatePlugin(
   const SrishtiPluginHostApi *hostApi) {
   if ((hostApi == NULL) || (hostApi->abiVersion != SRISHTI_PLUGIN_ABI_VERSION)) {
      return NULL;
   }

   memset(&gState, 0, sizeof(gState));
   gState.hostApi = hostApi;
   strncpy(gState.greeting, "Hello", sizeof(gState.greeting) - 1);

   memset(&gHandle, 0, sizeof(gHandle));
   gHandle.abiVersion = SRISHTI_PLUGIN_ABI_VERSION;
   gHandle.state      = &gState;
   gHandle.load       = echoLoad;
   gHandle.initialize = echoInitialize;
   gHandle.start      = echoStart;
   /* stop and unload stay null: this plugin has nothing to undo. */
   gHandle.lastError = echoLastError;
   return &gHandle;
}

SRISHTI_PLUGIN_EXPORT void srishtiDestroyPlugin(SrishtiPluginHandle *handle) {
   if (handle != NULL) {
      memset(handle, 0, sizeof(*handle));
   }
}
