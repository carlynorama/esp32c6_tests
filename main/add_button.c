/* Blink Example

   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/

// Needed for logging to serial monitor
// with TAG prefix
#include <stdio.h>
#include "esp_log.h"

// Needed for portTICK_PERIOD_MS
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

// Needed for io pins
#include "driver/gpio.h"

// Blinking related defines
#define BLINK_GPIO          15
#define BLINK_PERIOD_SLOW   2000
#define BLINK_PERIOD_FAST   500

// Button related defines
#define BOOT_BUTTON_NUM     9
#define MY_BUTTON_NUM BOOT_BUTTON_NUM
#define MY_BUTTON_PRESSED_STATE 0

// logging prefix
static const char *TAG = "simple_button";

// current state of the LED
static uint8_t s_led_state = 0;

//current blink period
static uint32_t current_blink_period = BLINK_PERIOD_SLOW;


//----------- LED
static void configure_led(void)
{
    ESP_LOGI(TAG, "Example configured to blink GPIO LED!");
    gpio_reset_pin(BLINK_GPIO);
    /* Set the GPIO as a push/pull output */
    gpio_set_direction(BLINK_GPIO, GPIO_MODE_OUTPUT);
}

static void blink_led(void)
{
    /* Set the GPIO level according to the state (LOW or HIGH)*/
    gpio_set_level(BLINK_GPIO, s_led_state);
}


//----------- Button

static void configure_button(void)
{
    gpio_set_direction(MY_BUTTON_NUM, GPIO_MODE_INPUT);
    //Redundant for boot pin.
    //MY_BUTTON_PRESSED_STATE == 0
    gpio_pullup_en(MY_BUTTON_NUM);

    //For use if pin is NOT boot pin, 
    //and button is active high
    //MY_BUTTON_PRESSED_STATE == 1
    //gpio_pulldown_en(MY_BUTTON_NUM);
    
}

static uint8_t read_button(){
    return (gpio_get_level(MY_BUTTON_NUM) == MY_BUTTON_PRESSED_STATE);
}

//----------- Configure Info 
static void reveal_configuration(void) {
    //gpio_dump_io_configuration(stdout, SOC_GPIO_VALID_GPIO_MASK);
    gpio_dump_io_configuration(stdout, (1ULL << BLINK_GPIO) | (1ULL << BOOT_BUTTON_NUM));
}

void app_main(void)
{
    // Configure the peripherals
    configure_led();
    configure_button();
    //print out the information
    reveal_configuration();


    while (1) {
        // pin HIGH is __LED OFF__ for the XIAO built in LED. 
        ESP_LOGI(TAG, "Turning the LED %s!", s_led_state == true ? "OFF":"ON");
        blink_led();
        /* Toggle the LED state */
        s_led_state = !s_led_state;
        // calculating the millis by hand based on the crystal speed is 
        // ANNNNNOOOOOOYYYYING. Keeping FreeRTOS. 
        if (read_button() == 1) {
            current_blink_period = BLINK_PERIOD_FAST;
        } else {
            current_blink_period = BLINK_PERIOD_SLOW;
        }
        vTaskDelay(current_blink_period / portTICK_PERIOD_MS);
    }
}
