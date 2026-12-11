/**
 * @file prj_util_systick.h
 * @author Ivan Tsekhavoi
 * @date 28/12/2021
 * @copyright © Promwad GmbH, 2005-2023.
 *
 * @copyright Use of this source code is governed by the respective Software development
 * agreement/Master service agreement concluded with the Promwad GmbH.
 */

/*!
 * @brief:	This file contains all the functions prototypes for the prj_util_systick
 *          firmware driver, as well as macros and necessary types.
 */

#ifndef prj_util_systick_h
#define prj_util_systick_h

/***************************************************************************************************
 * Includes
 **************************************************************************************************/

#include "prj_common.h"
#ifdef PRJ_DEVKIT_116
    #include "S32K116.h"
#else
    #include "S32K118.h"
#endif
/***************************************************************************************************
 * Definitions
 **************************************************************************************************/

#define PRJ_UTIL_SYSTICK_MS_IN_S            (uint32_t)1000          /*!< Conversion from ms to s. */
#define PRJ_UTIL_SYSTICK_US_IN_MS           (uint32_t)1000          /*!< Conversion from us to ms. */
#define PRJ_UTIL_SYSTICK_US_IN_S            (uint32_t)1000000       /*!< Conversion from us to s. */
#define PRJ_UTIL_SYSTICK_TICKS_IN_US        (uint32_t)40U           /*!< Systick ticks in one us with current frequency. */
#define PRJ_UTIL_SYSTICK_TICKS_IN_MS        (uint32_t)40000U        /*!< Systick ticks in one ms with current frequency. */
#define PRJ_UTIL_SYSTICK_PERIOD_IN_MS       (uint32_t)400U          /*!< One systick counting period in ms. */
#define PRJ_UTIL_SYSTICK_MASK_LEN           (uint32_t)24            /*!< Systick "Current" field in CVR length. */
#define PRJ_UTIL_SYSTICK_MASK               (uint32_t)0xffffff      /*!< Systick "Current" field in CVR max value. */
#define PRJ_UTIL_SYSTICK_MASK_CUSTOM_LEN    (uint32_t)24            /*!< Systick "Current" field in CVR length for 400ms period. */
#define PRJ_UTIL_SYSTICK_PERIOD_RVR         (uint32_t)0xf423ff      /*!< CVR max value for 400 ms. According to applied frequency \
                                                                            this is nearest rounded value for systick overflow. */
#define PRJ_UTIL_SYSTICK_PERIOD_PRECISE     (uint32_t)0xf42400
#define PRJ_UTIL_SYSTICK_NA                 (uint32_t)0xffffffff    /*!< Systick not available value */

/***************************************************************************************************
 * Macros
 **************************************************************************************************/
/***************************************************************************************************
 * Types
 **************************************************************************************************/

/*!
 *	@brief Custom systick struct.
 */
typedef struct
{
    uint32_t tick_offset;    /*!< Offset from the overflow event in ticks */
    uint32_t accum_tick;     /*!< Accumulator in ticks from 2 adjacent requests */
    uint32_t time_mark_tick; /*!< Current time mark in ticks */
} prj_util_systick_t;

/*!
 *	@brief Systick hw block overflow struct.
 */
typedef struct
{
    uint32_t overflow_count;     /*!< Counter of systick hw block overflow */
} prj_util_systick_overflow_counter_t;

/***************************************************************************************************
 * API
 **************************************************************************************************/

/*!
 * @name Initialization.
 * @{
 */

/*!
 * @brief Initialize and configure systicks to u_seconds.
 *
 * @return PRJ_SUCCESS if module successfully initialized
 */

prj_status_t prj_util_systick_init (void);

/*!
 * @brief Initialize prj_util_systick_t instance (sw systick). Set first time mark in tick.
 */
void prj_util_systick_instance_init (prj_util_systick_t *systick_inst);

/*!
 * @brief Clears instance of prj_util_systick_t struct.
 *
 * @param[out] systick_inst  pointer to prj_util_systick_t instance to be cleared.
 */
void prj_util_systick_clear_instance (prj_util_systick_t *systick_inst);

/*! @}*/

/*!
 * @name Control.
 * @{
 */

/*!
 * @brief Getter for a SysTick Current Value Register.
 *
 * @return SysTick current value.
 */
uint32_t prj_util_systick_mark_in_tick (void);

/*!
 * @brief Calculate delta in ticks from previous call.
 *
 * @param[out] systick_inst Related prj_util_systick_t instance, containing the last tick mark.
 *
 * @return Delta in ticks from previous call.
 */
uint32_t prj_util_systick_delta_mark_in_tick (prj_util_systick_t *systick_inst);

/*!
 * @brief Returns delta value in microseconds based on hw systick periphery from the previous call.
 *
 * @note Increase internal accumulator in ticks in @ref prj_util_systick_t instance by
 *       ticks delta and convert and store resulting value in accumulator into us. Maximum us delta value could
 *       be checked is 400 000.
 *
 * @param[out] systick_inst Related prj_util_systick_t instance, containing the last tick mark.
 *
 * @return Delta in us no greater than 400 000 us.
 */
uint32_t prj_util_systick_delta_mark_in_us (prj_util_systick_t *systick_inst);

/*! @}*/

/*!
 * @name Global API (For real hw instance).
 * @{
 */

/*!
 * @brief Countflag of the systick.
 *
 * @note WARNING! This function does not increase a systick overflow counter if countflag is set.
 *
 * @return Returns 1 if timer counted to 0 since the last read of this register.
 */
uint8_t prj_util_systick_countflag (void);

/*!
 * @brief Increase a systick overflow counter.
 *
 * @param[out] systick_inst Related prj_util_systick_t instance, containing accumulators in ms
 * 								to be increased.
 */
void prj_util_systick_increase_systick_overflow_counter (prj_util_systick_t *systick_inst);

/*!
 * @brief Getter for a systick overflow counter.
 *
 * @return Returns systick overflow counter.
 */
uint32_t prj_util_systick_get_systick_overflow_counter (void);

/*!
 * @brief Return global time in milliseconds based on systick.
 *
 * @param[out] systick_inst Related systick instance.
 *
 * @return Global time in ms from the start of the systick.
 */
uint32_t prj_util_systick_get_global_time_in_ms (prj_util_systick_t *systick_inst);

/*! @}*/

#endif /* prj_util_systick_h */

/***************************************************************************************************
 * EOF
 **************************************************************************************************/
