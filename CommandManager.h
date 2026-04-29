/*
 * Copyright (c) 2026 Embeddmo
 *
 * This file is part of an example application demonstrating the usage
 * of the Embeddmo Queue library.
 *
 * The Embeddmo Queue library is proprietary and is not included in this repository.
 *
 * This example code is provided for demonstration purposes only.
 * Redistribution and modification are permitted with attribution.
 *
 * For more information: https://embeddmo.com
 */
#ifndef _COMMAND_MANAGER_H
#define _COMMAND_MANAGER_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

#include "Queue.h"

 /* Structure representing a command. */
typedef struct
{
    uint8_t id;       /* ID of the command. */
    uint8_t priority; /* Priority of the command. */
} Command_t;

/* Example function to push commands in the queue. */
void CommandManager_Run(Queue_t *const queue);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* _COMMAND_MANAGER_H */
