#include "signaling.h"
#include <message_buffer.h>
#include <stdio.h>

MessageBufferHandle_t msg_handle = NULL;

void signal_handle_calculation(SemaphoreHandle_t request, SemaphoreHandle_t response, struct signal_data *data){
    printf("Waiting for request\n");
    if (xSemaphoreTake(request, portMAX_DELAY)) {
        printf("Request received\n");
        data->output = data->input + 5;
        printf("Sending response semaphore\n");;
        xSemaphoreGive(response);
    } 
    return;
}

BaseType_t signal_request_calculate(SemaphoreHandle_t request, SemaphoreHandle_t response, struct signal_data *data){
    printf("Requesting calculation\n");
    xSemaphoreGive(request);
    BaseType_t obtained = xSemaphoreTake(response, 500);
    printf("Response recieved\n");
    return obtained;
}
