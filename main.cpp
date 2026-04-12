#include <stdio.h>

#include "pico/stdlib.h"

#include "crypto.h"

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

QueueHandle_t queue;

// Task 1: Toggles an LED
void vTask1(void *pvParameters)
{
    int i = 0;

    for (;;)
    {
        // Code to turn LED ON
        vTaskDelay(pdMS_TO_TICKS(1000)); // Delay for 500ms
        // Code to turn LED OFF
        printf("Hello Task1: %d\n", i++);

        xQueueSend(queue, &i, 0);

        vTaskDelay(pdMS_TO_TICKS(1000)); // Delay for 500ms
    }
}

// Task 2: Prints status or performs a different action
void vTask2(void *pvParameters)
{
    int i = 0;
    int32_t rxInt = 0;
    BaseType_t res;
    TickType_t ticks = 3000 / portTICK_PERIOD_MS;

    for (;;)
    {
        // Perform second action (e.g., read sensor)
        //        printf("Hello Task2: %d\n", i++);
        //        vTaskDelay(pdMS_TO_TICKS(1000)); // Delay for 1000ms

        res = xQueueReceive(queue, &rxInt, ticks);
        if (res == pdPASS)
        {
            printf("Rx Queue %d\n", rxInt);
        }
        else
        {
            printf("Rx Queue Timeout\n");
        }
    }
}

int main(void)
{
    stdio_init_all();

    test_encrypt_cbc();
    test_decrypt_cbc();

    queue = xQueueCreate(8, sizeof(uint32_t));

    // Create Task 1
    xTaskCreate(vTask1, "LED Task", 1000, NULL, 1, NULL);

    // Create Task 2
    xTaskCreate(vTask2, "Sensor Task", 1000, NULL, 1, NULL);

    // Start the scheduler
    vTaskStartScheduler();

    for (;;)
        ; // Should never reach here
}

// int main()
// {

//     // Initialize TinyUSB stack
//     // board_init();
// while (1)
// {
//     stdio_init_all();
//     printf("Hello world\n");
//             sleep_ms(1000);

// }

// }