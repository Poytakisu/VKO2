//ykkösen haluan ja läpi.

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>

// Led pin configurations
static const struct gpio_dt_spec red = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
static const struct gpio_dt_spec green = GPIO_DT_SPEC_GET(DT_ALIAS(led1), gpios);
static const struct gpio_dt_spec yellow = GPIO_DT_SPEC_GET(DT_ALIAS(led2), gpios);

// Red led thread initialization
#define STACKSIZE 500
#define PRIORITY 5
void red_led_task(void *, void *, void*);
void yellow_led_task(void *, void *, void*);
void green_led_task(void *, void *, void*);
K_THREAD_DEFINE(red_thread,STACKSIZE,red_led_task,NULL,NULL,NULL,PRIORITY,0,0);
K_THREAD_DEFINE(yellow_thread,STACKSIZE,yellow_led_task,NULL,NULL,NULL,PRIORITY,0,0);
K_THREAD_DEFINE(green_thread,STACKSIZE,green_led_task,NULL,NULL,NULL,PRIORITY,0,0);

int led_state = 0;
// 1-> punainen
// 2-> Keltainen
// 3-> Vihreä
// Main program
int main(void)
{
	init_led();
        led_state = 1;
	return 0;
}

// Initialize leds
int  init_led() {

	// Red led pin initialization
	int ret = gpio_pin_configure_dt(&red, GPIO_OUTPUT_ACTIVE);
	if (ret < 0) {
		printk("Error: Red led configure failed\n");		
		return ret;
	}
	// set led off
	gpio_pin_set_dt(&red,0);

	// Green led pin initialization
	ret = gpio_pin_configure_dt(&green, GPIO_OUTPUT_ACTIVE);
	if (ret < 0) {
		printk("Error: Green led configure failed\n");		
		return ret;
	}
	// set led off
	gpio_pin_set_dt(&green,0);

	printk("Led initialized ok\n");
	
	return 0;
}

// Task to handle red led
void red_led_task(void *, void *, void*) {
	
	printk("Red led thread started\n");
	while (true) {
                if (led_state == 1) {
                        // 1. set led on 
                        gpio_pin_set_dt(&red,1);
                        printk("Red on\n");
                        // 2. sleep for 2 seconds
                        k_sleep(K_SECONDS(1));
                        // 3. set led off
                        gpio_pin_set_dt(&red,0);
                        printk("Red off\n");
                        // 4. sleep for 2 seconds
                        k_sleep(K_SECONDS(1));
                        led_state = 2;
                }
                k_msleep(100);
	}
}
// Task to handle yellow led (red + green combination)
void yellow_led_task(void *, void *, void*) {
	
	printk("Yellow led thread started\n");
	while (true) {
                if (led_state == 2) {
                        // 1. set red and green on (creates yellow)
                        gpio_pin_set_dt(&red,1);
                        gpio_pin_set_dt(&green,1);
                        printk("Yellow on (red+green)\n");
                        // 2. sleep for 1 second
                        k_sleep(K_SECONDS(1));
                        // 3. set red and green off
                        gpio_pin_set_dt(&red,0);
                        gpio_pin_set_dt(&green,0);
                        printk("Yellow off\n");
                        // 4. sleep for 1 second
                        k_sleep(K_SECONDS(1));
                        led_state = 3;
                }
                k_msleep(100);
	}
}
// Task to handle green led
void green_led_task(void *, void *, void*) {
	
	printk("Green led thread started\n");
	while (true) {
                if (led_state == 3) {
                        // 1. set led on 
                        gpio_pin_set_dt(&green,1);
                        printk("Green on\n");
                        // 2. sleep for 2 seconds
                        k_sleep(K_SECONDS(1));
                        // 3. set led off
                        gpio_pin_set_dt(&green,0);
                        printk("Green off\n");
                        // 4. sleep for 2 seconds
                        k_sleep(K_SECONDS(1));
                        led_state = 1;
                }
                k_msleep(100);
                
	}
}