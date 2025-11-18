#include <stdio.h>
#include "nvs_flash.h"
#include "nvs.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "CONTADOR_NVS";

void app_main(void)
{
    // Inicializar NVS
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    // Abrir NVS en modo lectura/escritura
    nvs_handle_t my_handle;
    ret = nvs_open("storage", NVS_READWRITE, &my_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Error al abrir NVS (%s)", esp_err_to_name(ret));
        return;
    }

    // Leer el contador actual
    int32_t contador = 0;
    ret = nvs_get_i32(my_handle, "contador", &contador);
    
    switch (ret) {
        case ESP_OK:
            ESP_LOGI(TAG, "Contador leído de NVS: %ld", (long)contador);
            break;
        case ESP_ERR_NVS_NOT_FOUND:
            ESP_LOGI(TAG, "Contador no encontrado, iniciando en 0");
            contador = 0;
            break;
        default:
            ESP_LOGE(TAG, "Error al leer contador (%s)", esp_err_to_name(ret));
            nvs_close(my_handle);
            return;
    }

    // Incrementar el contador
    contador++;
    ESP_LOGI(TAG, "=================================");
    ESP_LOGI(TAG, "   REINICIO NÚMERO: %ld", (long)contador);
    ESP_LOGI(TAG, "=================================");

    // Guardar el nuevo valor
    ret = nvs_set_i32(my_handle, "contador", contador);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Error al guardar contador (%s)", esp_err_to_name(ret));
    }

    // Confirmar los cambios en NVS
    ret = nvs_commit(my_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Error al hacer commit (%s)", esp_err_to_name(ret));
    } else {
        ESP_LOGI(TAG, "Contador guardado exitosamente en NVS");
    }

    // Cerrar NVS
    nvs_close(my_handle);

    // Mantener el programa corriendo
    while(1) {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}