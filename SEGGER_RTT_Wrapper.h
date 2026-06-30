#ifndef __SEGGER_RTT_QUACKQUACK_WRAPPER_H__
#define __SEGGER_RTT_QUACKQUACK_WRAPPER_H__

#ifndef RM_COMMS_SPI_CFG_EXTRA_LOG
    #define RM_COMMS_SPI_CFG_EXTRA_LOG 1
#endif

#include <stdint.h>

/* Function prototype */
void QQ_PRINT_ARRAY(const void *p_arr, uint32_t size);

#if (RM_COMMS_SPI_CFG_EXTRA_LOG==1)

    /**************************************************************************************************
     * Include RTT/SEGGER_RTT.h and stdarg.h for using SEGGER_RTT_printf and variadic arguments
     * in the DEBUG_INFO macro. In case that RM_COMMS_SPI_CFG_EXTRA_LOG is set to 1.
     **************************************************************************************************/
    #include "RTT/SEGGER_RTT.h"
    #include "stdarg.h"

    /**************************************************************************************************
     * Definition of the wrapper macro that uses SEGGER_RTT_printf to print formatted debug information.
     **************************************************************************************************/

    #ifndef SEGGER_RTT_DEFAULT_BUFFER_INDEX
        #define SEGGER_RTT_DEFAULT_BUFFER_INDEX   (0U)
    #endif /*SEGGER_RTT_DEFAULT_BUFFER_INDEX*/

    /**
     * @brief  Macro to log generic info.
     */
    #ifndef QQ_INFO
        #define QQ_INFO(__fmt__, ...)             SEGGER_RTT_printf(                        \
                                                      SEGGER_RTT_DEFAULT_BUFFER_INDEX,  \
                                                      "\n[INFO] "                       \
                                                      __fmt__,                          \
                                                      ##__VA_ARGS__)
    #endif /*QQ_INFO*/

    /**
     * @brief  Macro to log generic printf.
     */
    #ifndef QQ_PRINTF
        #define QQ_PRINTF(__fmt__, ...)           SEGGER_RTT_printf(                        \
                                                      SEGGER_RTT_DEFAULT_BUFFER_INDEX,  \
                                                      __fmt__,                          \
                                                      ##__VA_ARGS__)
    #endif /*QQ_PRINTF*/

    /**
     * @brief  Macro to log function entry.
     */
    #ifndef QQ_ENTRY
        #define QQ_ENTRY(__fmt__, ...)            SEGGER_RTT_printf(                        \
                                                      SEGGER_RTT_DEFAULT_BUFFER_INDEX,  \
                                                      "\n[--->] "                       \
                                                      __fmt__,                          \
                                                      ##__VA_ARGS__)
    #endif /*QQ_ENTRY*/

    /**
     * @brief  Macro to log function exit.
     */
    #ifndef QQ_EXIT
        #define QQ_EXIT(__fmt__, ...)             SEGGER_RTT_printf(                        \
                                                      SEGGER_RTT_DEFAULT_BUFFER_INDEX,  \
                                                      "\n[<---] "                       \
                                                      __fmt__,                          \
                                                      ##__VA_ARGS__)
    #endif /*QQ_EXIT*/

    /**
     * @brief  Macro to log function exit with a non-numeric status code.
     */
    #ifndef QQ_EXIT_CODE
        #define QQ_EXIT_CODE(__code__, __fmt__, ...) SEGGER_RTT_printf(                     \
                                                         SEGGER_RTT_DEFAULT_BUFFER_INDEX,   \
                                                         "\n[<---] "                        \
                                                         __fmt__                            \
                                                         " | CODE: " #__code__,             \
                                                         ##__VA_ARGS__)
    #endif /*QQ_EXIT_CODE*/

    /**
     * @brief  Macro to log an error message and trigger a breakpoint.
     */
    #ifndef TEST_BREAK_POINT
        #define TEST_BREAK_POINT(MSG)               /* Wrap execution to ensure safe macro usage */ \
                                                    do {                                            \
                                                        QQ_INFO("An error occurred! " MSG);         \
                                                        /* Halt execution and trigger breakpoint */ \
                                                        __BKPT();                                   \
                                                    } while(0)
    #endif /*TEST_BREAK_POINT*/

    /**
     * @brief  Macro to log and execute a function call with variadic arguments.
     */
    #ifndef TEST_CALL_VOID_FN
        #define TEST_CALL_VOID_FN(FN, ...)          /* Safe do-while wrapper */                     \
                                                    do {                                            \
                                                        QQ_INFO("Call `" #FN "()`");                \
                                                        FN(__VA_ARGS__);                            \
                                                    } while(0)
    #endif /*TEST_CALL_VOID_FN*/

    /**
     * @brief  Macro to log, execute a function, and internally log its unsigned int return value.
     */
    #ifndef TEST_CALL_UINT_FN
        #define TEST_CALL_UINT_FN(FN, ...)          /* Safe do-while wrapper */                     \
                                                    do {                                            \
                                                        QQ_INFO("Call `" #FN "()`");                \
                                                        unsigned int _ret = FN(__VA_ARGS__);        \
                                                        QQ_INFO("`" #FN "()` returned 0x%X", _ret); \
                                                    } while(0)
    #endif /*TEST_CALL_UINT_FN*/

    /**
     * @brief  Macro to log, execute a function, assign its return value to VAR, and log it.
     */
    #ifndef TEST_CALL_UINT_ASSIGN_FN
        #define TEST_CALL_UINT_ASSIGN_FN(VAR, FN, ...) /* Safe do-while wrapper */                  \
                                                    do {                                            \
                                                        QQ_INFO("Call `" #FN "()`");                \
                                                        VAR = FN(__VA_ARGS__);                      \
                                                        QQ_INFO("`" #FN "()` returned 0x%X", VAR);  \
                                                    } while(0)
    #endif /*TEST_CALL_UINT_ASSIGN_FN*/

#endif /*RM_COMMS_SPI_CFG_EXTRA_LOG*/

#if (!defined(RM_COMMS_SPI_CFG_EXTRA_LOG)) || (RM_COMMS_SPI_CFG_EXTRA_LOG==0)

    /**************************************************************************************************
     * Include stdarg.h for variadic arguments wrapper.
     * In case that RM_COMMS_SPI_CFG_EXTRA_LOG is set to 0 or not defined.
     **************************************************************************************************/
    #include "stdarg.h"

    /**************************************************************************************************
     * Definition of the wrapper macro that uses variadic arguments to discard debug information.
     **************************************************************************************************/

    #ifndef QQ_INFO
        #define QQ_INFO(__fmt__, ...)
    #endif /*QQ_INFO*/

    #ifndef QQ_PRINTF
        #define QQ_PRINTF(__fmt__, ...)
    #endif /*QQ_PRINTF*/

    #ifndef QQ_ENTRY
        #define QQ_ENTRY(__fmt__, ...)
    #endif /*QQ_ENTRY*/

    #ifndef QQ_EXIT
        #define QQ_EXIT(__fmt__, ...)
    #endif /*QQ_EXIT*/

    #ifndef QQ_EXIT_CODE
        #define QQ_EXIT_CODE(__code__, __fmt__, ...)
    #endif /*QQ_EXIT_CODE*/

    #ifndef TEST_BREAK_POINT
        #define TEST_BREAK_POINT(MSG)               /* Safe do-while wrapper */                     \
                                                    do {                                            \
                                                        /* Halt execution and trigger breakpoint */ \
                                                        __BKPT();                                   \
                                                    } while(0)
    #endif /*TEST_BREAK_POINT*/

    #ifndef TEST_CALL_VOID_FN
        #define TEST_CALL_VOID_FN(FN, ...)          /* Safe do-while wrapper */                     \
                                                    do {                                            \
                                                        FN(__VA_ARGS__);                            \
                                                    } while(0)
    #endif /*TEST_CALL_VOID_FN*/

    #ifndef TEST_CALL_UINT_FN
        #define TEST_CALL_UINT_FN(FN, ...)          /* Safe do-while wrapper */                     \
                                                    do {                                            \
                                                        /* Execute function and discard return */   \
                                                        (void)FN(__VA_ARGS__);                      \
                                                    } while(0)
    #endif /*TEST_CALL_UINT_FN*/

    #ifndef TEST_CALL_UINT_ASSIGN_FN
        #define TEST_CALL_UINT_ASSIGN_FN(VAR, FN, ...) /* Safe do-while wrapper */                  \
                                                    do {                                            \
                                                        VAR = FN(__VA_ARGS__);                      \
                                                    } while(0)
    #endif /*TEST_CALL_UINT_ASSIGN_FN*/

#endif /*RM_COMMS_SPI_CFG_EXTRA_LOG*/

#endif /* __SEGGER_RTT_QUACKQUACK_WRAPPER_H__ */
