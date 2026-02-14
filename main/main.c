#include <stdio.h>
 #include "freertos/FreeRTOS.h" 
 #include "freertos/task.h" 
 #include "esp_log.h" 
 #include <rcl/rcl.h> 
 #include <rclc/rclc.h> 
 #include <rclc/executor.h> 
 #include <std_msgs/msg/int32.h> 

 static const char *TAG = "micro_ros_app"; 
 
 /* micro-ROS entities */ 
 rcl_publisher_t publisher; 
 std_msgs__msg__Int32 msg; 

 void timer_callback(rcl_timer_t *timer, int64_t last_call_time) 
 { 
    (void) last_call_time;
 
    if (timer != NULL) 
    {   msg.data++; 
        rcl_publish(&publisher, &msg, NULL); 
        ESP_LOGI(TAG, "Published fake sensor value: %ld", msg.data); 
    } 
} 

void micro_ros_task(void *arg) 
{ 
    rcl_allocator_t allocator = rcl_get_default_allocator(); 
    rclc_support_t support; 
    rcl_node_t node; 
    rcl_timer_t timer; 
    rclc_executor_t executor; /* Initialize micro-ROS support */ 
    rclc_support_init(&support, 0, NULL, &allocator); 

    /* Create node */ 
    rclc_node_init_default( &node, "esp32_sensor_node", "", &support ); 

    /* Create publisher */ 
    rclc_publisher_init_default( &publisher, 
                                &node, 
                                ROSIDL_GET_MSG_TYPE_SUPPORT(std_msgs, msg, Int32), 
                                "fake_sensor_value" ); 
    /* Create timer (1 second) */ 
    rclc_timer_init_default( &timer, 
                                &support, 
                                RCL_MS_TO_NS(1000), 
                                timer_callback ); 
    
    /* Create executor */ 
    rclc_executor_init( &executor, 
                        &support.context, 
                        1, 
                        &allocator ); 

    rclc_executor_add_timer(&executor, &timer); msg.data = 0; 
    ESP_LOGI(TAG, "micro-ROS publisher started"); 
    while (1) 
    { 
        rclc_executor_spin_some(&executor, RCL_MS_TO_NS(100)); 
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

    void app_main(void) 
    {
         xTaskCreate( micro_ros_task,
                     "micro_ros_task", 
                     8192, // IMPORTANT: stack size
                      NULL, 
                      5, 
                      NULL );
    }