#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_timer.h"

#include "button.h"
#include "led.h"

static const char *TAG = "UART homework";

#define UART_PORT UART_NUM_1
#define UART_TX_PIN GPIO_NUM_17
#define UART_RX_PIN GPIO_NUM_18
#define UART_RTS_PIN  UART_PIN_NO_CHANGE
#define UART_CTS_PIN  UART_PIN_NO_CHANGE
#define UART_BAUD 9600
#define UART_BUF_SIZE (256)

#define BTN_PIN GPIO_NUM_0
#define LED_PIN GPIO_NUM_4

void handleButton(Button *b);

Led led = {
    .pin = LED_PIN,
};
Button btn = {
    .pin = BTN_PIN,
    .onPress = &handleButton,
};

void handleButton(Button *b) {
    uart_write_bytes(UART_PORT, "T", 1);
    ESP_LOGI(TAG, "Button pressed");
}

void app_main() {
    uart_config_t uart_config = {
        .baud_rate = UART_BAUD,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    ESP_ERROR_CHECK(uart_driver_install(UART_PORT, UART_BUF_SIZE * 2, 0, 0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(UART_PORT, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(UART_PORT, UART_TX_PIN, UART_RX_PIN, UART_RTS_PIN, UART_CTS_PIN));

    initButton(&btn);
    initLed(&led);

    while(1) {
        uint32_t nowMs = (uint32_t)(esp_timer_get_time() / 1000);
        updateButton(&btn, nowMs);

        uint8_t c;
        if (uart_read_bytes(UART_PORT, &c, 1, 0) == 1) {
            if (c == 'T') {
                toggleLed(&led);
                ESP_LOGI(TAG, "Reiceved signal, led state is %s", led.isOn ? "on" : "of");
            }
        }

        vTaskDelay(1);
    }
}