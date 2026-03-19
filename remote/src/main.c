#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/logging/log.h>
#include <zephyr/ipc/ipc_service.h>
LOG_MODULE_REGISTER(RISCV);

static volatile bool bound;

static void ep_bound(void *priv) {
    bound = true;
}

static struct ipc_service_cb callbacks = {
    .bound = ep_bound,
};

static struct ipc_ept_cfg configs = {
    .name = "ipc_test",
    .cb = &callbacks,
};

int main(void) {
    const struct device *ipc_instance;
    struct ipc_ept ep;
    uint8_t msg = 0x12; 

    ipc_instance = DEVICE_DT_GET(DT_NODELABEL(ipc0)); 
    
    ipc_service_register_endpoint(ipc_instance, &ep, &configs);
    
    while (!bound) {
        k_sleep(K_MSEC(10));
    }

    while (1) {
        k_sleep(K_SECONDS(5));
        ipc_service_send(&ep, &msg, sizeof(msg));
        LOG_INF("VPR: Sent wakeup signal to M33\n");
    }
    return 0;
}
