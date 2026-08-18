#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define AIN1_GPIO GPIO_NUM_16
#define AIN2_GPIO GPIO_NUM_17
#define BIN1_GPIO GPIO_NUM_18
#define BIN2_GPIO GPIO_NUM_19

// Standard 4-step full-step sequence
const int step_sequence[4][4] = {
    {1, 0, 1, 0},
    {0, 1, 1, 0},
    {0, 1, 0, 1},
    {1, 0, 0, 1}
};

void set_motor_pins(int a1, int a2, int b1, int b2) {
    gpio_set_level(AIN1_GPIO, a1);
    gpio_set_level(AIN2_GPIO, a2);
    gpio_set_level(BIN1_GPIO, b1);
    gpio_set_level(BIN2_GPIO, b2);
}

void step_motor(int steps, int direction) {
    static int current_step = 0;
    
    for (int i = 0; i < steps; i++) {
        if (direction > 0) {
            current_step = (current_step + 1) % 4; // Forward
        } else {
            current_step = (current_step - 1 + 4) % 4; // Reverse
        }
        
        set_motor_pins(
            step_sequence[current_step][0], 
            step_sequence[current_step][1], 
            step_sequence[current_step][2], 
            step_sequence[current_step][3]
        );
        vTaskDelay(pdMS_TO_TICKS(10)); // Adjust speed here
    }
}

void app_main(void)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << AIN1_GPIO) | (1ULL << AIN2_GPIO) | 
                        (1ULL << BIN1_GPIO) | (1ULL << BIN2_GPIO),
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf);

	// Move 100 steps forward
	step_motor(100, -1);
	
	vTaskDelay(pdMS_TO_TICKS(500)); // Pause for half a second
	
	// Move 100 steps in reverse
	step_motor(100, 1);


    // Stop coils
    set_motor_pins(0, 0, 0, 0);
}