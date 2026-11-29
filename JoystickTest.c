#include "libopencm3/stm32/adc.h" //Needed to convert analogue signals to digital
#include "libopencm3/stm32/rcc.h"   //Needed to enable clocks for particular GPIO ports
#include "libopencm3/stm32/gpio.h"  //Needed to define things on the GPIO

int main(void) {
    
    rcc_periph_clock_enable(RCC_ADC12); //Enable clock for ADC registers 1 and 2
    rcc_periph_clock_enable(RCC_GPIOA); //Enable clock for GPIO Port A
    rcc_periph_clock_enable(RCC_GPIOC); //Enable clock for GPIO Port C

    gpio_mode_setup(GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, GPIO6);            //GPIO Port Name, GPIO Mode, GPIO Push Up Pull Down Mode, GPIO Pin Number
    gpio_set_output_options(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO6);   //GPIO Port Name, GPIO Pin Driver Type, GPIO Pin Speed, GPIO Pin Number

    gpio_mode_setup(GPIOA, GPIO_MODE_INPUT, GPIO_PUPD_NONE, GPIO4);            //GPIO Port Name, GPIO Mode, GPIO Push Up Pull Down Mode, GPIO Pin Number
    gpio_set_output_options(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO4);   //GPIO Port Name, GPIO Pin Driver Type, GPIO Pin Speed, GPIO Pin Number

    gpio_mode_setup(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO1);            //GPIO Port Name, GPIO Mode, GPIO Push Up Pull Down Mode, GPIO Pin Number
    gpio_set_output_options(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO1);   //GPIO Port Name, GPIO Pin Driver Type, GPIO Pin Speed, GPIO Pin Number
    gpio_mode_setup(GPIOA, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO0);            //GPIO Port Name, GPIO Mode, GPIO Push Up Pull Down Mode, GPIO Pin Number
    gpio_set_output_options(GPIOA, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO0);   //GPIO Port Name, GPIO Pin Driver Type, GPIO Pin Speed, GPIO Pin Number

    gpio_mode_setup(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO1);            //GPIO Port Name, GPIO Mode, GPIO Push Up Pull Down Mode, GPIO Pin Number
    gpio_set_output_options(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO1);   //GPIO Port Name, GPIO Pin Driver Type, GPIO Pin Speed, GPIO Pin Number
    gpio_mode_setup(GPIOC, GPIO_MODE_ANALOG, GPIO_PUPD_NONE, GPIO0);            //GPIO Port Name, GPIO Mode, GPIO Push Up Pull Down Mode, GPIO Pin Number
    gpio_set_output_options(GPIOC, GPIO_OTYPE_PP, GPIO_OSPEED_100MHZ, GPIO0);   //GPIO Port Name, GPIO Pin Driver Type, GPIO Pin Speed, GPIO Pin Number



    adc_power_off(ADC1);  //Turn off ADC register 1 whist we set it up

    adc_set_clk_prescale(ADC1, ADC_CCR_CKMODE_DIV1);  //Setup a scaling, none is fine for this
    adc_disable_external_trigger_regular(ADC1);   //We don't need to externally trigger the register...
    adc_set_right_aligned(ADC1);  //Make sure it is right aligned to get more usable values
    adc_set_sample_time_on_all_channels(ADC1, ADC_SMPR_SMP_61DOT5CYC);  //Set up sample time
    adc_set_resolution(ADC1, ADC_CFGR1_RES_12_BIT);  //Get a good resolution

    adc_power_on(ADC1);  //Finished setup, turn on ADC register 1



    //Joystick 1

    uint8_t channelArray[] = {1};  //Define a channel that we want to look at
    adc_set_regular_sequence(ADC1, 1, channelArray);  //Set up the channel
    adc_start_conversion_regular(ADC1);  //Start converting the analogue signal

    while(!(adc_eoc(ADC1)));  //Wait until the register is ready to read data

    uint32_t valueA1 = adc_read_regular(ADC1);  //Read the value from the register and channel


    uint8_t channelArray[] = {2};  //Define a channel that we want to look at
    adc_set_regular_sequence(ADC1, 1, channelArray);  //Set up the channel
    adc_start_conversion_regular(ADC1);  //Start converting the analogue signal

    while(!(adc_eoc(ADC1)));  //Wait until the register is ready to read data

    uint32_t valueA2 = adc_read_regular(ADC1);  //Read the value from the register and channel


    //Joystick 2
    
    uint8_t channelArray[] = {6};  //Define a channel that we want to look at
    adc_set_regular_sequence(ADC1, 1, channelArray);  //Set up the channel
    adc_start_conversion_regular(ADC1);  //Start converting the analogue signal

    while(!(adc_eoc(ADC1)));  //Wait until the register is ready to read data

    uint32_t valueB1 = adc_read_regular(ADC1);  //Read the value from the register and channel


    uint8_t channelArray[] = {7};  //Define a channel that we want to look at
    adc_set_regular_sequence(ADC1, 1, channelArray);  //Set up the channel
    adc_start_conversion_regular(ADC1);  //Start converting the analogue signal

    while(!(adc_eoc(ADC1)));  //Wait until the register is ready to read data

    uint32_t valueB2 = adc_read_regular(ADC1);  //Read the value from the register and channel
    


    //Slap a breakpoint somewhere above or here to figure out what the min max values are for the joysticks

    //As I didn't have the joysticks to see, i'll say that minimum value = 0, and max value = 32767
    //This is just for logic and subsitute the correct values later
    const uint32_t min_JoystickValue = 0;
    const uint32_t max_JoystickValue = 32767;

    Boolean isJoystickA = true;
    if (gpio_get(GPIOA, GPIO4)) {isJoystickA = !isJoystickA; gpio_clear(GPIOB, GPIO6); gpio_clear(GPIOB, GPIO7);}

    if (isJoystickA) {
        gpio_set(GPIOA, GPIO8);     //A8 LED on for joystick A

        if (valueA1 = min_JoystickValue || valueA1 = max_JoystickValue) {
            gpio_set(GPIOA, GPIO6);     //Sets A6
        }
        else {
            gpio_clear(GPIOA, GPIO6);
        }
        if (valueA2 = min_JoystickValue || valueA2 = max_JoystickValue) {
            gpio_set(GPIOA, GPIO7);     //Sets A7
        }
        else {
            gpio_clear(GPIOA, GPIO7);
        }
    }
    if (isJoystickA == false) {
        gpio_clear(GPIOB, GPIO8);   //A8 LED off for joystick B

        if (valueB1 = min_JoystickValue || valueB1 = max_JoystickValue) {
            gpio_set(GPIOB, GPIO6);     //Sets B6
        }
        else {
            gpio_clear(GPIOB, GPIO6);
        }
        if (valueB2 = min_JoystickValue || valueB2 = max_JoystickValue) {
            gpio_set(GPIOB, GPIO7);     //Sets B7
        }
        else {
            gpio_clear(GPIOB, GPIO7);
        }
    }
    
}


