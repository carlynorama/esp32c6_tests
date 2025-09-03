/* Blink Example

   This example code is in the Public Domain (or CC0 licensed, at your option.)

   Unless required by applicable law or agreed to in writing, this
   software is distributed on an "AS IS" BASIS, WITHOUT WARRANTIES OR
   CONDITIONS OF ANY KIND, either express or implied.
*/

// Needed for logging to serial monitor
#include <stdio.h>
#include "esp_log.h"

// Needed for portTICK_PERIOD_MS
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
// Needed for io pins
#include "driver/gpio.h"

#define BLINK_GPIO 15
#define BLINK_PERIOD 2000

// logging prefix
static const char *TAG = "simple_blink";

static uint8_t s_led_state = 0;

static void blink_led(void)
{
    /* Set the GPIO level according to the state (LOW or HIGH)*/
    gpio_set_level(BLINK_GPIO, s_led_state);
}

static void configure_led(void)
{
    ESP_LOGI(TAG, "Example configured to blink GPIO LED!");
    gpio_reset_pin(BLINK_GPIO);
    /* Set the GPIO as a push/pull output */
    gpio_set_direction(BLINK_GPIO, GPIO_MODE_OUTPUT);
}

void app_main(void)
{
    /* Configure the peripheral according to the LED type */
    configure_led();

    while (1) {
        // pin HIGH is __LED OFF__ for the XIAO built in LED. 
        ESP_LOGI(TAG, "Turning the LED %s!", s_led_state == true ? "OFF":"ON");
        blink_led();
        /* Toggle the LED state */
        s_led_state = !s_led_state;
        // calculating the millis by hand based on the crystal speed is 
        // ANNNNNOOOOOOYYYYING. Keeping FreeRTOS. 
        vTaskDelay(BLINK_PERIOD / portTICK_PERIOD_MS);
    }
}
