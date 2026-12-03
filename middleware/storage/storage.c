/**
 * @file storage.c
 * @author Vaibhav Bansal
 * @brief This file contains the implementation of storage related functions
 * @version 0.1
 * @date 2026-12-03
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include "esp_spiffs.h"
#include <string.h>
#include <sys/unistd.h>
#include "esp_err.h"
#include "esp_log.h"
#include "cJSON.h"
#include "system_common.h"

#include <stdio.h>
#include <dirent.h>

static const char *TAG = "STORAGE";

/**
 * @brief API to Init ESP SPIFFS file storate system
 * 
 * @return esp_err_t : ESP_OK  if success or error code.
 */
esp_err_t Middleware_storage_init()
{
    ESP_LOGI(TAG, "Initializing Storage..");

    esp_vfs_spiffs_conf_t conf = {
      .base_path = "/spiffs",
      .partition_label = NULL,
      .max_files = MAX_FILE_STORE,
      .format_if_mount_failed = true
    };

    // Use settings defined above to initialize and mount SPIFFS filesystem.
    // Note: esp_vfs_spiffs_register is an all-in-one convenience function.
    esp_err_t ret = esp_vfs_spiffs_register(&conf);

    if (ret != ESP_OK)
    {
        if (ret == ESP_FAIL)
        {
            ESP_LOGE(TAG, "Failed to mount or format filesystem");
        } 
        else if (ret == ESP_ERR_NOT_FOUND)
        {
            ESP_LOGE(TAG, "Failed to find SPIFFS partition");
        }
        else
        {
            ESP_LOGE(TAG, "Failed to initialize SPIFFS (%s)", esp_err_to_name(ret));
        }
        return ESP_FAIL;
    }


    size_t total = 0, used = 0;
    ret = esp_spiffs_info(conf.partition_label, &total, &used);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Failed to get SPIFFS partition information (%s). Formatting...", esp_err_to_name(ret));
        esp_spiffs_format(conf.partition_label);
        return ESP_FAIL;
    }
    else
    {
        ESP_LOGI(TAG, "Partition size: total: %d, used: %d", total, used);
    }

    // Check consistency of reported partition size info.
    if (used > total)
    {
        ESP_LOGW(TAG, "Number of used bytes cannot be larger than total. Performing SPIFFS_check().");
        ret = esp_spiffs_check(conf.partition_label);
        // Could be also used to mend broken files, to clean unreferenced pages, etc.
        // More info at https://github.com/pellepl/spiffs/wiki/FAQ#powerlosses-contd-when-should-i-run-spiffs_check
        if (ret != ESP_OK)
        {
            ESP_LOGE(TAG, "SPIFFS_check() failed (%s)", esp_err_to_name(ret));
            return ESP_FAIL;
        }
        else
        {
            ESP_LOGI(TAG, "SPIFFS_check() successful");
        }
    }
    return ESP_OK;
}

/**
 * @brief API to read file content from storage
 * 
 * @param file_name : File name
 * @param read_data : Pointer to data storage in RAM
 * @return esp_err_t : ESP_OK  if success or error code.
 */
esp_err_t Middleware_Storage_ReadFile(char* file_name, char* read_data)
{
    esp_err_t ret = ESP_OK;
    char file_path[20] = {0};

    sprintf(file_path, "/spiffs/%s", file_name);

    FILE* fread_fd = fopen(file_path, "r");
    if (fread_fd == NULL) {
        ESP_LOGE(TAG, "Failed to open file (%s) for reading", file_name);
        ret = ESP_FAIL;
    }

    if (fread_fd != NULL)
    {
        fgets(read_data, MAX_FILE_SIZE, fread_fd);
    }

    ESP_LOGD(TAG, "Read File: %s (%s)", file_name, read_data);

    fclose(fread_fd);
    return ret;
}

/**
 * @brief API to write content in file into storage
 * 
 * @param file_name : File Name
 * @param write_data : Pointer to data to be stored in Flash
 * @return esp_err_t : ESP_OK  if success or error code.
 */
esp_err_t Middleware_Storage_WriteFile(char* file_name, char* write_data)
{
    esp_err_t ret = ESP_OK;
    char file_path[20] = {0};

    sprintf(file_path, "/spiffs/%s", file_name);

    FILE* fwrite_fd = fopen(file_path, "w+");
    if (fwrite_fd == NULL) {
        ESP_LOGE(TAG, "Failed to open file (%s) for writing", file_name);
        ret = ESP_FAIL;
    }

    fprintf(fwrite_fd, "%s", write_data);

    ESP_LOGE(TAG, "file (%s) write successful", file_name);

    fclose(fwrite_fd);
    return ret;
}

/**
 * @brief API to append content in file into storage
 * 
 * @param file_name : File Name
 * @param write_data : Pointer to data to be appended in Flash
 * @return esp_err_t : ESP_OK  if success or error code.
 */
esp_err_t Middleware_Storage_AppendFile(char* file_name, char* write_data)
{
    char file_path[20] = {0};

    sprintf(file_path, "/spiffs/%s", file_name);
    FILE* fwrite_fd = fopen(file_path, "a");
    if (fwrite_fd == NULL) {
        ESP_LOGE(TAG, "Failed to open file %s for append", file_name);
    }

    fprintf(fwrite_fd, "%s", write_data);

    ESP_LOGI(TAG, "file %s append successful", file_name);

    fclose(fwrite_fd);
    return ESP_OK;
}

/**
 * @brief API to get the file size present in storage
 * @return int: File Size
 */
int Middleware_Storage_GetFileSize(char *file_name)
{ 
    char file_path[20] = {0};

    sprintf(file_path, "/spiffs/%s", file_name);
    FILE* fp = fopen(file_path, "r");

    if (fp == NULL) { 
        ESP_LOGE(TAG, "File %s Not Found!", file_name); 
        return -1; 
    } 
  
    fseek(fp, 0L, SEEK_END); 
  
    int res = ftell(fp); 
  
    fclose(fp); 
  
    return res; 
}

/**
 * @brief API to get the avaiable flash size in storage partition
 * 
 * @return uint32_t 
 */
uint32_t Middleware_Storage_GetAvailableFlashSize()
{
    size_t total = 0, used = 0;
    esp_err_t ret = ESP_OK;
    ret = esp_spiffs_info(NULL, &total, &used);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Failed to get SPIFFS partition information (%s). Formatting...", esp_err_to_name(ret));
        esp_spiffs_format(NULL);
        return ESP_FAIL;
    }
    if(total > used)
    {
        return total - used;
    }
    else
    {
        return 0;
    }
    return 0;
}


