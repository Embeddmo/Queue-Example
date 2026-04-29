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
#include "CommandManager.h"

void CommandManager_Run(Queue_t *const queue)
{
    /* Counts how many times the function has been executed. */
    static uint32_t runCounter = 0UL;

    runCounter++;

    /* If the function is called 1000 times, push high priority command to the queue. */
    if (runCounter == 1000)
    {
        Command_t highPrioCommand =
        {
            .id = 1UL,
            .priority = 5UL
        };

        Queue_Enqueue(queue, &highPrioCommand);
    }
    else if ((runCounter % 1000UL) == 0UL)
    {
        /* On every 1000 call of the function push low priority command to the queue. */
        Command_t lowPrioCommand =
        {
            .id = (runCounter / 1000UL),
            .priority = 1
        };

        Queue_Enqueue(queue, &lowPrioCommand);
    }
}
