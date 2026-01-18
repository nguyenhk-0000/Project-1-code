#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"


#define drive_seat GPIO_NUM_11
#define pass_seat GPIO_NUM_12
#define drive_belt GPIO_NUM_13
#define pass_belt GPIO_NUM_17
#define ignite GPIO_NUM_18
#define buzzer GPIO_NUM_4
#define LED_RED GPIO_NUM_2 //blue not avaiable 
#define LED_GREEN GPIO_NUM_21


void app_main(void)
{
    /* ---------- GPIO CONFIGURATION ---------- */

    // Reset pins
    gpio_reset_pin(drive_seat);
    gpio_reset_pin(pass_seat);
    gpio_reset_pin(drive_belt);
    gpio_reset_pin(pass_belt);
    gpio_reset_pin(ignite);
    gpio_reset_pin(buzzer);
    gpio_reset_pin(LED_RED);
    gpio_reset_pin(LED_GREEN);

    // Inputs
    gpio_set_direction(drive_seat, GPIO_MODE_INPUT);
    gpio_set_direction(pass_seat, GPIO_MODE_INPUT);
    gpio_set_direction(drive_belt, GPIO_MODE_INPUT);
    gpio_set_direction(pass_belt, GPIO_MODE_INPUT);
    gpio_set_direction(ignite, GPIO_MODE_INPUT);

    // Internal pull-downs (button → 3.3V)
    gpio_pulldown_en(drive_seat);
    gpio_pulldown_en(pass_seat);
    gpio_pulldown_en(drive_belt);
    gpio_pulldown_en(pass_belt);
    gpio_pulldown_en(ignite);

    gpio_pullup_dis(drive_seat);
    gpio_pullup_dis(pass_seat);
    gpio_pullup_dis(drive_belt);
    gpio_pullup_dis(pass_belt);
    gpio_pullup_dis(ignite);

    // Outputs
    gpio_set_direction(buzzer, GPIO_MODE_OUTPUT);
    gpio_set_direction(LED_RED, GPIO_MODE_OUTPUT);    // BLUE substitute
    gpio_set_direction(LED_GREEN, GPIO_MODE_OUTPUT);

    gpio_set_level(buzzer, 0);
    gpio_set_level(LED_RED, 0);
    gpio_set_level(LED_GREEN, 0);

    /* ---------- STATE VARIABLES ---------- */

    bool welcome_shown = false;
    bool ignition_used = false;
    bool lastDriveSeat = false;

    printf("System ready.\n");

    /* ---------- MAIN LOOP ---------- */
    while (1) {

        bool driveSeat = gpio_get_level(drive_seat);
        bool passSeat  = gpio_get_level(pass_seat);
        bool driveBelt = gpio_get_level(drive_belt);
        bool passBelt  = gpio_get_level(pass_belt);
        bool ignition  = gpio_get_level(ignite);

        /* ---- Welcome Message (once, on sit-down) ---- */
        if (driveSeat && !lastDriveSeat && !welcome_shown) {
            printf("Welcome to enhanced alarm system model 218-W25.\n");
            welcome_shown = true;
        }
        lastDriveSeat = driveSeat;

        /* ---- Green LED: ignition enabled ---- */
        if (driveSeat && passSeat && driveBelt && passBelt && !ignition_used) {
            gpio_set_level(LED_GREEN, 1);
        } else {
            gpio_set_level(LED_GREEN, 0);
        }

        /* ---- Ignition Button (ONE TRY ONLY) ---- */
        if (ignition && !ignition_used) {
            ignition_used = true;

            if (driveSeat && passSeat && driveBelt && passBelt) {
                // Normal ignition
                gpio_set_level(LED_GREEN, 0);
                gpio_set_level(LED_RED, 1);   // Engine started (blue substitute)
                printf("Engine started.\n");
            } else {
                // Ignition inhibited
                gpio_set_level(buzzer, 1);
                printf("Ignition inhibited.\n");

                if (!driveSeat)  printf("Driver seat not occupied.\n");
                if (!passSeat)   printf("Passenger seat not occupied.\n");
                if (!driveBelt)  printf("Driver seatbelt not fastened.\n");
                if (!passBelt)   printf("Passenger seatbelt not fastened.\n");
            }
        }

        vTaskDelay(50 / portTICK_PERIOD_MS);
    }
}
