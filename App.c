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
#include <stddef.h>
#include <stdio.h>

#include "CommandManager.h"

/* Defines the number of items that the queue can store. */
#define COMMAND_QUEUE_STORAGE_SIZE (10UL)

/* Defines the threshold at which the queue should be consumed. */
#define COMMAND_QUEUE_CONSUME_THRESHOLD (COMMAND_QUEUE_STORAGE_SIZE / 2UL)

/* Defines the priority for important commands. */
#define COMMAND_QUEUE_HIGH_PRIORITY_COMMAND (5U)

/* Helper function to process all commands in the queue. */
static void ProcessAllCommands(Queue_t *const commandQueue);

/* Helper function to process only the first command in the queue. */
static void ProcessSingleCommand(Queue_t *const commandQueue);

int main(void)
{
    /* Memory buffer needed for managing the queue. */
    static QueueBuffer_t commandQueueBuffer;

    /* Storage needed for items of the command structure. */
    static Command_t commandQueueStorage[COMMAND_QUEUE_STORAGE_SIZE];

    /* Initialise the command queue. */
    Queue_t *commandQueue = Queue_Init(&commandQueueBuffer, commandQueueStorage,
                                       COMMAND_QUEUE_STORAGE_SIZE, sizeof(Command_t));

    /* Main loop of the application. Exit the loop after 10000 runs. */
    /* Error codes checking and processing is skipped for simplicity. */
    for (uint32_t loopCounter = 0UL; loopCounter < 10000UL; loopCounter++)
    {
        size_t queueSize = 0UL;

        /* Run an example function to push commands in the queue. */
        CommandManager_Run(commandQueue);

        /* Process the queue only if it has sufficient number of commands. */
        Queue_GetSize(commandQueue, &queueSize);
        if (queueSize >= COMMAND_QUEUE_CONSUME_THRESHOLD)
        {
            /* Process all commands and remove them from the queue. */
            ProcessAllCommands(commandQueue);
        }
        else
        {
            Command_t commandItem;

            /* Peek the priority of the next command in the queue and process it only if
               it's a high priority command. */
            if ((Queue_Peek(commandQueue, &commandItem) == QUEUE_ERR_NONE) &&
                (commandItem.priority >= COMMAND_QUEUE_HIGH_PRIORITY_COMMAND))
            {
                /* Process only the next command and remove it from the queue. */
                ProcessSingleCommand(commandQueue);
            }
        }
    }

    return 0;
}

static void ProcessAllCommands(Queue_t *const commandQueue)
{
    Command_t commandItem;
    bool isEmpty = false;

    /* Dequeue items from the queue until it's empty. */
    while (isEmpty == false)
    {
        Queue_IsEmpty(commandQueue, &isEmpty);
        if (isEmpty == false)
        {
            Queue_Dequeue(commandQueue, &commandItem);
            printf("Process command: %u, priority: %u\n", commandItem.id,
                                                          commandItem.priority);
        }
    }
}

static void ProcessSingleCommand(Queue_t *const commandQueue)
{
    Command_t commandItem;

    Queue_Dequeue(commandQueue, &commandItem);
    printf("Process command: %u, priority: %u\n", commandItem.id, commandItem.priority);
}
