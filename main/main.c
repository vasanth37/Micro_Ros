#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"

#include <rcl/rcl.h>
#include <rclc/rclc.h>
#include <rclc/executor.h>

static const char *TAG = "micro_ros";

void app_main(void)
{
    ESP_LOGI(TAG, "micro-ROS app started");

    rcl_allocator_t allocator = rcl_get_default_allocator();
    rclc_support_t support;

    rclc_support_init(&support, 0, NULL, &allocator);

    while (1) {
        ESP_LOGI(TAG, "micro-ROS running...");
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}
