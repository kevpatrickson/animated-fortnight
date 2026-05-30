#include <stdio.h>
#include "tusb.h"
#include <bsp/board_api.h>
#include "pico/stdlib.h"

#include "crypto.h"

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
// #include "pico/stdio_usb.h"
#include "pico/bootrom.h"
// #include "flash_utils.h"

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

// #include <stdio.h>
// #include "flash_utils.h"

// int main()
// {
//     char addr[80];

//     sprintf(addr, "address = %x", ds_get_address_persistent());
//     return 0;
// }

extern int ADDR_FILL;

int main(void)
{
    // Initialize TinyUSB stack
    board_init();
    tusb_init();

    // TinyUSB board init callback after init
    if (board_init_after_tusb)
    {
        board_init_after_tusb();
    }



    stdio_init_all();

    // The project is compiled to use both USB and UART stdio
    // USB stdio I/O allows board reset and code loading without enabling
    // bootset mode but we want the debug output to go to the UART

    // stdio_set_driver_enabled(&stdio_usb, false);
    stdio_set_driver_enabled(&stdio_uart, true);

    // printf("Starting\n");
    // printf("Going to boot mode in 10s");
    // sleep_ms(10000);
    //  reset_usb_boot(0, 0);



    while (1)
    {

        // TinyUSB device task | must be called regurlarly
        tud_task();
        // sleep_ms(5000);
        // printf("tick\n");

        // custom tasks
        // custom_cdc_task();
    }



    uint8_t *p,
        *end;

    p = (uint8_t *)&ADDR_FILL;
    printf("Fill Address: %08X\n", p);

    for (int k = 0; k < 64; k++)
    {
        printf("%02X, ", *p++);
    }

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