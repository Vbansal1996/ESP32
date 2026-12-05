/**
 * @file ble_peripheral.c
 * @author Vaibhav Bansal
 * @brief This file contains the implementation of BLE peripheral for smartwatch data transfer
 * @version 0.1
 * @date 2026-12-06
 * 
 * @copyright Copyright (c) 2026
 * 
 */

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "esp_log.h"
#include "esp_err.h"
#include "nvs_flash.h"

#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"

#include "host/ble_hs.h"
#include "host/ble_gap.h"
#include "host/ble_gatt.h"
#include "host/ble_uuid.h"

#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"

#include "battery_manager.h"
#include "health_manager.h"
#include "motion_handler.h"

static const char *TAG_BLE = "BLE_MIDDLEWARE";

/* =====================================================
   BLE CONNECTION
===================================================== */

static uint16_t conn_handle = BLE_HS_CONN_HANDLE_NONE;
static uint8_t own_addr_type;

/* GATT characteristic handles */

static uint16_t hr_handle;
static uint16_t plx_handle;
static uint16_t battery_handle;

static uint16_t steps_handle;
static uint16_t activity_handle;
static uint16_t status_handle;

/* Client notification subscriptions */

static void start_advertising(void);

static bool hr_subscribed;
static bool plx_subscribed;
static bool battery_subscribed;

static bool steps_subscribed;
static bool activity_subscribed;
static bool status_subscribed;

/* =====================================================
   SMARTWATCH SENSOR DATA

   Replace these dummy values with sensor drivers.
===================================================== */

typedef struct
{
    uint8_t heart_rate;
    uint8_t spo2;

    float battery_per;
    float battery_mv;

    uint8_t activity_type;

    uint8_t ppg_status;
    uint8_t imu_status;
    uint8_t charging_status;
    uint8_t error_code;

} smartwatch_data_t;
smartwatch_data_t watch_data;

/* =====================================================
   CUSTOM UUID DEFINITIONS

   Base:
   7b2a1000-8e57-4f12-9a6b-1234567890ab

   Activity Service:
   7b2a1000-8e57-4f12-9a6b-1234567890ab

   Status Service:
   7b2a2000-8e57-4f12-9a6b-1234567890ab
===================================================== */

static const ble_uuid128_t activity_service_uuid =
    BLE_UUID128_INIT(
        0xab, 0x90, 0x78, 0x56,
        0x34, 0x12, 0x6b, 0x9a,
        0x12, 0x4f, 0x57, 0x8e,
        0x00, 0x10, 0x2a, 0x7b
    );

static const ble_uuid128_t steps_uuid =
    BLE_UUID128_INIT(
        0xab, 0x90, 0x78, 0x56,
        0x34, 0x12, 0x6b, 0x9a,
        0x12, 0x4f, 0x57, 0x8e,
        0x01, 0x10, 0x2a, 0x7b
    );

static const ble_uuid128_t activity_uuid =
    BLE_UUID128_INIT(
        0xab, 0x90, 0x78, 0x56,
        0x34, 0x12, 0x6b, 0x9a,
        0x12, 0x4f, 0x57, 0x8e,
        0x02, 0x10, 0x2a, 0x7b
    );

static const ble_uuid128_t status_service_uuid =
    BLE_UUID128_INIT(
        0xab, 0x90, 0x78, 0x56,
        0x34, 0x12, 0x6b, 0x9a,
        0x12, 0x4f, 0x57, 0x8e,
        0x00, 0x20, 0x2a, 0x7b
    );

static const ble_uuid128_t status_uuid =
    BLE_UUID128_INIT(
        0xab, 0x90, 0x78, 0x56,
        0x34, 0x12, 0x6b, 0x9a,
        0x12, 0x4f, 0x57, 0x8e,
        0x01, 0x20, 0x2a, 0x7b
    );

/* =====================================================
   BYTE ENCODING HELPERS
===================================================== */

static void put_u16(uint8_t *p, uint16_t value)
{
    p[0] = value & 0xFF;
    p[1] = (value >> 8) & 0xFF;
}

static void put_u32(uint8_t *p, uint32_t value)
{
    p[0] = value & 0xFF;
    p[1] = (value >> 8) & 0xFF;
    p[2] = (value >> 16) & 0xFF;
    p[3] = (value >> 24) & 0xFF;
}

/*
 * Bluetooth IEEE-11073 SFLOAT:
 * 12-bit signed mantissa
 * 4-bit signed decimal exponent
 *
 * 98.0 = mantissa 980, exponent -1
 */
static uint16_t make_sfloat(uint16_t value)
{
    uint16_t mantissa = value * 10;
    return (uint16_t)(0xF000 | (mantissa & 0x0FFF));
}

static uint8_t hr_data[2];
static uint8_t plx_data[5];
static uint8_t plx_features[2] = {0, 0};

static int watch_access( uint16_t conn, uint16_t attr, struct ble_gatt_access_ctxt *ctxt, void *arg)
{
    uint8_t buffer[32];
    uint16_t len = 0;

    memset(buffer, 0, sizeof(buffer));

    if (ctxt->op != BLE_GATT_ACCESS_OP_READ_CHR)
    {
        return BLE_ATT_ERR_UNLIKELY;
    }

    if (attr == hr_handle)
    {
        buffer[0] = 0x00;
        buffer[1] = watch_data.heart_rate;
        len = 2;
    }
    else if (attr == plx_handle)
    {
        buffer[0] = 0x00;
        put_u16( &buffer[1], make_sfloat(watch_data.spo2));
        put_u16( &buffer[3], make_sfloat(watch_data.heart_rate));
        len = 5;
    }
    else if (attr == 0)
    {
        return BLE_ATT_ERR_UNLIKELY;
    }
    else if (attr == battery_handle)
    {
        buffer[0] = watch_data.battery_per;
        len = 1;
    }
    else if (attr == steps_handle)
    {
        put_u32(buffer, 0);
        len = 4;
    }
    else if (attr == activity_handle)
    {
        buffer[0] = watch_data.activity_type;
        buffer[1] = 0x00;
        put_u16( &buffer[2], 0x01);
        len = 4;
    }
    else if (attr == status_handle)
    {
        buffer[0] = watch_data.ppg_status;
        buffer[1] = watch_data.imu_status;
        buffer[2] = watch_data.charging_status;
        buffer[3] = watch_data.error_code;
        len = 4;
    }
    else
    {
        return BLE_ATT_ERR_UNLIKELY;
    }

    if (os_mbuf_append(ctxt->om, buffer, len) != 0)
    {
        return BLE_ATT_ERR_INSUFFICIENT_RES;
    }
    return 0;
}

static int plx_features_access( uint16_t conn, uint16_t attr, struct ble_gatt_access_ctxt *ctxt, void *arg)
{
    if (ctxt->op != BLE_GATT_ACCESS_OP_READ_CHR)
    {
        return BLE_ATT_ERR_UNLIKELY;
    }

    if (os_mbuf_append( ctxt->om, plx_features,sizeof(plx_features)) != 0)
    {
        return BLE_ATT_ERR_INSUFFICIENT_RES;
    }
    return 0;
}

static int device_info_access( uint16_t conn, uint16_t attr, struct ble_gatt_access_ctxt *ctxt,void *arg)
{
    const char *value = NULL;
    if (ctxt->op != BLE_GATT_ACCESS_OP_READ_CHR)
    {
        return BLE_ATT_ERR_UNLIKELY;
    }

    switch ((uintptr_t)arg)
    {
        case 1:
            value = "SAMPLE MANUFACTURER";
        break;

        case 2:
            value = "ESP32 Smartwatch";
        break;

        case 3:
            value = "1.0.0";
        break;

        default:
            return BLE_ATT_ERR_UNLIKELY;
    }

    if (os_mbuf_append( ctxt->om, value,strlen(value)) != 0)
    {
        return BLE_ATT_ERR_INSUFFICIENT_RES;
    }
    return 0;
}

static const struct ble_gatt_svc_def gatt_services[] =
{
    /* -----------------------------------------------
       HEART RATE SERVICE: 0x180D
    ------------------------------------------------ */

    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = BLE_UUID16_DECLARE(0x180D),

        .characteristics =
        (struct ble_gatt_chr_def[])
        {
            {
                .uuid = BLE_UUID16_DECLARE(0x2A37),
                .access_cb = watch_access,
                .flags =
                    BLE_GATT_CHR_F_READ |
                    BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &hr_handle
            },
            {0}
        }
    },

    /* -----------------------------------------------
       PULSE OXIMETER SERVICE: 0x1822
    ------------------------------------------------ */

    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = BLE_UUID16_DECLARE(0x1822),

        .characteristics =
        (struct ble_gatt_chr_def[])
        {
            {
                .uuid = BLE_UUID16_DECLARE(0x2A5F),
                .access_cb = watch_access,
                .flags = BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &plx_handle
            },

            {
                .uuid = BLE_UUID16_DECLARE(0x2A60),
                .access_cb = plx_features_access,
                .flags = BLE_GATT_CHR_F_READ
            },

            {0}
        }
    },

    /* -----------------------------------------------
       BATTERY SERVICE: 0x180F
    ------------------------------------------------ */

    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = BLE_UUID16_DECLARE(0x180F),

        .characteristics =
        (struct ble_gatt_chr_def[])
        {
            {
                .uuid = BLE_UUID16_DECLARE(0x2A19),
                .access_cb = watch_access,
                .flags =
                    BLE_GATT_CHR_F_READ |
                    BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &battery_handle
            },
            {0}
        }
    },

    /* -----------------------------------------------
       DEVICE INFORMATION: 0x180A
    ------------------------------------------------ */

    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = BLE_UUID16_DECLARE(0x180A),

        .characteristics =
        (struct ble_gatt_chr_def[])
        {
            {
                .uuid = BLE_UUID16_DECLARE(0x2A29),
                .access_cb = device_info_access,
                .arg = (void *)1,
                .flags = BLE_GATT_CHR_F_READ
            },

            {
                .uuid = BLE_UUID16_DECLARE(0x2A24),
                .access_cb = device_info_access,
                .arg = (void *)2,
                .flags = BLE_GATT_CHR_F_READ
            },

            {
                .uuid = BLE_UUID16_DECLARE(0x2A26),
                .access_cb = device_info_access,
                .arg = (void *)3,
                .flags = BLE_GATT_CHR_F_READ
            },

            {0}
        }
    },

    /* -----------------------------------------------
       CUSTOM ACTIVITY SERVICE
    ------------------------------------------------ */

    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = &activity_service_uuid.u,

        .characteristics =
        (struct ble_gatt_chr_def[])
        {
            /* Step count: uint32 */

            {
                .uuid = &steps_uuid.u,
                .access_cb = watch_access,
                .flags =
                    BLE_GATT_CHR_F_READ |
                    BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &steps_handle
            },

            /* Activity: 4 bytes */

            {
                .uuid = &activity_uuid.u,
                .access_cb = watch_access,
                .flags =
                    BLE_GATT_CHR_F_READ |
                    BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &activity_handle
            },

            {0}
        }
    },

    /* -----------------------------------------------
       CUSTOM WATCH STATUS SERVICE
    ------------------------------------------------ */

    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = &status_service_uuid.u,

        .characteristics =
        (struct ble_gatt_chr_def[])
        {
            {
                .uuid = &status_uuid.u,
                .access_cb = watch_access,
                .flags =
                    BLE_GATT_CHR_F_READ |
                    BLE_GATT_CHR_F_NOTIFY,
                .val_handle = &status_handle
            },

            {0}
        }
    },

    {0}
};

static void send_notification( uint16_t handle, const uint8_t *data, uint16_t length, bool enabled)
{
    if (conn_handle == BLE_HS_CONN_HANDLE_NONE)
        return;

    if (!enabled || handle == 0)
        return;

    struct os_mbuf *om = ble_hs_mbuf_from_flat(data, length);

    if (om == NULL)
        return;

    int rc = ble_gatts_notify_custom( conn_handle, handle, om);

    if (rc != 0)
    {
        os_mbuf_free_chain(om);
        ESP_LOGW( TAG_BLE, "Notification failed: %d", rc);
    }
}

static void smartwatch_send_data(void)
{
    uint8_t steps[4];
    uint8_t activity[4];
    uint8_t status[4];

    /* Heart rate */

    hr_data[0] = 0x00;
    hr_data[1] = watch_data.heart_rate;

    send_notification( hr_handle, hr_data, sizeof(hr_data), hr_subscribed);

    /* SpO2 + Pulse Rate */

    plx_data[0] = 0x00;
    put_u16( &plx_data[1], make_sfloat(watch_data.spo2));
    put_u16( &plx_data[3],make_sfloat(watch_data.heart_rate));
    send_notification( plx_handle, plx_data, sizeof(plx_data), plx_subscribed);

    /* Battery */
    send_notification( battery_handle, (uint8_t *)&watch_data.battery_per, 1, battery_subscribed);

    /* Step count */
    put_u32(steps, 0);
    send_notification( steps_handle, steps, sizeof(steps),steps_subscribed);

    /* Activity */
    activity[0] = watch_data.activity_type;
    activity[1] = 0x00;

    put_u16( &activity[2], 0x01);

    send_notification( activity_handle, activity, sizeof(activity), activity_subscribed);

    /* Watch status */

    status[0] = watch_data.ppg_status;
    status[1] = watch_data.imu_status;
    status[2] = watch_data.charging_status;
    status[3] = watch_data.error_code;

    send_notification( status_handle, status, sizeof(status), status_subscribed);
}

static int gap_event( struct ble_gap_event *event, void *arg)
{
    switch (event->type)
    {
        case BLE_GAP_EVENT_CONNECT:
        {
            if (event->connect.status == 0)
            {
                conn_handle = event->connect.conn_handle;
                ESP_LOGI(TAG_BLE, "BLE Connected");
            }
            else
            {
                ESP_LOGW(TAG_BLE, "Connection failed");
                start_advertising();
            }
        }
        break;
        
        case BLE_GAP_EVENT_DISCONNECT:
        {
            ESP_LOGI(TAG_BLE, "BLE Disconnected");
            conn_handle = BLE_HS_CONN_HANDLE_NONE;
            hr_subscribed = false;
            plx_subscribed = false;
            battery_subscribed = false;
            steps_subscribed = false;
            activity_subscribed = false;
            status_subscribed = false;
            start_advertising();
        }
        break;

        case BLE_GAP_EVENT_SUBSCRIBE:
        {
            if (event->subscribe.attr_handle == hr_handle)
                hr_subscribed = event->subscribe.cur_notify;

            if (event->subscribe.attr_handle == plx_handle)
                plx_subscribed = event->subscribe.cur_notify;

            if (event->subscribe.attr_handle == battery_handle)
                battery_subscribed = event->subscribe.cur_notify;

            if (event->subscribe.attr_handle == steps_handle)
                steps_subscribed = event->subscribe.cur_notify;

            if (event->subscribe.attr_handle == activity_handle)
                activity_subscribed = event->subscribe.cur_notify;

            if (event->subscribe.attr_handle == status_handle)
                status_subscribed = event->subscribe.cur_notify;

            ESP_LOGI(TAG_BLE, "BLE Subscription changed");
        }
        break;

        default:
        break;
    }
    return 0;
}

static void start_advertising(void)
{
    struct ble_hs_adv_fields fields;
    memset(&fields, 0, sizeof(fields));
    const char *name = "ESP32_SMARTWATCH";

    fields.flags = BLE_HS_ADV_F_DISC_GEN | BLE_HS_ADV_F_BREDR_UNSUP;

    fields.name = (uint8_t *)name;
    fields.name_len = strlen(name);
    fields.name_is_complete = 1;

    int rc = ble_gap_adv_set_fields(&fields);

    if (rc != 0)
    {
        ESP_LOGE(TAG_BLE, "Advertising fields error: %d", rc);
        return;
    }

    struct ble_gap_adv_params params;
    memset(&params, 0, sizeof(params));

    params.conn_mode = BLE_GAP_CONN_MODE_UND;
    params.disc_mode = BLE_GAP_DISC_MODE_GEN;

    rc = ble_gap_adv_start( own_addr_type, NULL, BLE_HS_FOREVER, &params, gap_event, NULL);

    if (rc == 0)
        ESP_LOGI(TAG_BLE, "Advertising started");
    else
        ESP_LOGE(TAG_BLE, "Advertising error: %d", rc);
}

static void ble_on_sync(void)
{
    int rc = ble_hs_id_infer_auto(0,&own_addr_type);

    if (rc != 0)
    {
        ESP_LOGE(TAG_BLE, "Address inference failed");
        return;
    }
    start_advertising();
}

static void ble_host_task(void *param)
{
    ESP_LOGI(TAG_BLE, "NimBLE host started");
    nimble_port_run();
    nimble_port_freertos_deinit();
}


/**
 * @brief API used to start the smartwatch sensor task for data transfer over BLE
 * 
 */
void Middleware_BLEPeripheral_SmartwatchSensor_Task(void *arg)
{
    while (1)
    {
        Middleware_GetHealthStatus(&watch_data.heart_rate, &watch_data.spo2, &watch_data.ppg_status);
        Middleware_GetBatteryStatus(&watch_data.battery_mv, &watch_data.battery_per, &watch_data.charging_status);
        Middleware_GetActivityStatus(&watch_data.activity_type);

        watch_data.imu_status = 1;
        watch_data.error_code = 0;

        smartwatch_send_data();

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

/**
 * @brief API used to initialize the BLE peripheral for smartwatch data transfer
 * 
 */
void Middleware_BLEPeripheral_Init(void)
{
    ESP_LOGI(TAG_BLE, "Starting ESP32 Smartwatch BLE");

    /* Initialize NimBLE */
    ESP_ERROR_CHECK(nimble_port_init());

    /* Initialize standard GAP/GATT */
    ble_svc_gap_init();
    ble_svc_gatt_init();
    ble_svc_gap_device_name_set("ESP32_SMARTWATCH");

    /* Register application services */
    int rc = ble_gatts_count_cfg(gatt_services);
    if (rc != 0)
    {
        ESP_LOGE(TAG_BLE, "GATT count error: %d", rc);
        return;
    }
    rc = ble_gatts_add_svcs(gatt_services);

    if (rc != 0)
    {
        ESP_LOGE(TAG_BLE, "GATT registration error: %d", rc);
        return;
    }

    /* Register BLE synchronization callback */
    ble_hs_cfg.sync_cb = ble_on_sync;

    /* Start BLE host */
    nimble_port_freertos_init(ble_host_task);

    ESP_LOGI(TAG_BLE, "Smartwatch BLE initialization complete");
}
