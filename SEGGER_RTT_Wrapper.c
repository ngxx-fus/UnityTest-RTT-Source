#include "SEGGER_RTT_Wrapper.h"

/**
 * @brief  Function to print an array in HEX format (8 bytes per line)
 */
void QQ_PRINT_ARRAY(const void *p_arr, uint32_t size)
{
#if (RM_COMMS_SPI_CFG_EXTRA_LOG==1)
    if (p_arr == NULL || size == 0)
    {
        return;
    }

    const unsigned char *p_bytes = (const unsigned char *)p_arr;
    for (uint32_t i = 0; i < size; i++)
    {
        if ((i % 8) == 0)
        {
            SEGGER_RTT_printf(SEGGER_RTT_DEFAULT_BUFFER_INDEX, "\n[INFO] ARR: ");
        }
        SEGGER_RTT_printf(SEGGER_RTT_DEFAULT_BUFFER_INDEX, "%02X", p_bytes[i]);
    }
#else
    /* Do nothing if log is disabled */
    (void)p_arr;
    (void)size;
#endif
}
