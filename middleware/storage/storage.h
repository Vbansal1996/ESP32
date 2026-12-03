#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include "esp_err.h"

/**
 * @brief API to Init ESP SPIFFS file storate system
 * 
 * @return esp_err_t : ESP_OK  if success or error code.
 */
esp_err_t Middleware_storage_init(void);

/**
 * @brief API to read file content from storage
 * 
 * @param file_name : File name
 * @param read_data : Pointer to data storage in RAM
 * @return esp_err_t : ESP_OK  if success or error code.
 */
esp_err_t Middleware_Storage_ReadFile(char* file_name, char* read_data);

/**
 * @brief API to write content in file into storage
 * 
 * @param file_name : File Name
 * @param write_data : Pointer to data to be stored in Flash
 * @return esp_err_t : ESP_OK  if success or error code.
 */
esp_err_t Middleware_Storage_WriteFile(char* file_name, char* write_data);

/**
 * @brief API to append content in file into storage
 * 
 * @param file_name : File Name
 * @param write_data : Pointer to data to be appended in Flash
 * @return esp_err_t : ESP_OK  if success or error code.
 */
esp_err_t Middleware_Storage_AppendFile(char* file_name, char* write_data);

/**
 * @brief API to get the file size present in storage
 * @return int: File Size
 */
int Middleware_Storage_GetFileSize(char *file_name);

#ifdef __cplusplus
}
#endif