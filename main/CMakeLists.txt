set(EXT_INCLUDES "3rdparty/cJSON")

set(EXT_SRCS "3rdparty/cJSON/cJSON.c")

set(CORE_INCLUDES "core/include")

set(CORE_SRCS "core/UUID.c"
              "core/DigitalIO.c"
              "core/PWM.c"
              "core/Console.c"
              "core/Modules.c"
              "core/NVM.c"
              "core/WiFi.c"
              "core/WiFiModule.c"
              "core/HTTPServer.c"
              "core/MQTTClient.c")

set(INCLUDES ${EXT_INCLUDES}
             ${CORE_INCLUDES}
             "include")

set(SRCS ${EXT_SRCS}
         ${CORE_SRCS}
         "app_main.c"
         "CareLight.c"
         "Color.c"
         "CareLightHTTPServer.c"
         "CareLightMQTTClient.c")

set(REQUIRES esp_driver_gpio
             esp_driver_ledc
             efuse 
             esp_wifi
             esp_http_server
             nvs_flash
             mqtt
             spiffs)

idf_component_register(SRCS ${SRCS}
                       REQUIRES ${REQUIRES}
                       PRIV_REQUIRES spi_flash console
                       INCLUDE_DIRS ${INCLUDES})
