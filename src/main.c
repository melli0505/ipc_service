#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/logging/log.h>
#include <zephyr/ipc/ipc_service.h>
LOG_MODULE_REGISTER(M33);

static void ipc_received(const void *data, size_t len, void *priv) {
    LOG_INF("M33: Woken up! Message received from VPR.\n");
}

static struct ipc_service_cb callbacks = {
    .received = ipc_received,
};

static struct ipc_ept_cfg configs = {
    .name = "ipc_test_m33",
    .cb = &callbacks,
};

int main(void) {
    const struct device *ipc_instance;
    struct ipc_ept ep;
    
    ipc_instance = DEVICE_DT_GET(DT_NODELABEL(ipc0)); 
    ipc_service_register_endpoint(ipc_instance, &ep, &configs);

    while (1) {
        LOG_INF("M33: Entering deep sleep...\n");
        k_sleep(K_FOREVER); 
    }
    return 0;
}
