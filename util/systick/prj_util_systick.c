/**
 * @file prj_util_systick.c
 * @author Ivan Tsekhavoi
 * @date 28/12/2021
 * @copyright © Promwad GmbH, 2005-2023.
 *
 * @copyright Use of this source code is governed by the respective Software development
 * agreement/Master service agreement concluded with the Promwad GmbH.
 */

/*!
 * @brief:	This file provides a utility functions to manage an embedded ARM core system timer.
 * 			The @ref prj_util_systick_init() function initializes a SYSTICK registers. The API
 * 			section allows to use multiple SW timers and get a current value of the timer in ticks.
 */

/***************************************************************************************************
 * Includes
 **************************************************************************************************/

#include "prj_util_systick.h"

/***************************************************************************************************
 * Definitions
 **************************************************************************************************/

/***************************************************************************************************
 * Macros
 **************************************************************************************************/

/***************************************************************************************************
 * Types
 **************************************************************************************************/

/***************************************************************************************************
 * Variables
 **************************************************************************************************/

/*!<	Pointer to a S32_SysTick_Type instance. */
#ifndef CEEDLING
    static
#endif
S32_SysTick_Type *SYS_Tick_Instance = S32_SysTick;

#ifndef CEEDLING
    static
#endif
prj_util_systick_overflow_counter_t systick_overflow_counter;

/***************************************************************************************************
 * Static functions declaration
 **************************************************************************************************/

/***************************************************************************************************
 * API
 **************************************************************************************************/

prj_status_t prj_util_systick_init (void)
{
    prj_status_t prj_status;

    SYS_Tick_Instance->RVR = PRJ_UTIL_SYSTICK_PERIOD_RVR;
    SYS_Tick_Instance->CSR = S32_SysTick_CSR_ENABLE_MASK;
#ifndef CEEDLING
    SYS_Tick_Instance->CVR = 1;
#endif

    /**
     * @note used if systick freq = system bus devided by 1 (otherwise by 16)
    S32_SysTick->CSR |= S32_SysTick_CSR_CLKSOURCE_MASK;
    */

    // Indicates overflow
    if (SYS_Tick_Instance->CVR != 0U)
    {
        prj_status = PRJ_SUCCESS;
    }
    else
    {
        prj_status = PRJ_ERROR_INVALID_STATE;
    }

    return prj_status;
}

inline void prj_util_systick_instance_init (prj_util_systick_t *systick_inst)
{
    // Ensures init values of 0 for all struct fields.
    prj_util_systick_clear_instance (systick_inst);

    // Set init value for for mark in ticks.
    systick_inst->time_mark_tick = prj_util_systick_mark_in_tick();
    systick_inst->tick_offset = PRJ_UTIL_SYSTICK_PERIOD_RVR - systick_inst->time_mark_tick;
    systick_inst->accum_tick = PRJ_UTIL_SYSTICK_PERIOD_PRECISE - systick_inst->time_mark_tick;
}

inline void prj_util_systick_clear_instance (prj_util_systick_t *systick_inst)
{
    systick_inst->time_mark_tick = 0;
    systick_inst->tick_offset = 0;
    systick_inst->accum_tick = 0;
}

inline uint32_t prj_util_systick_mark_in_tick (void)
{
    return SYS_Tick_Instance->CVR;
}

uint32_t prj_util_systick_delta_mark_in_tick (prj_util_systick_t *systick_inst)
{
    uint32_t delta_ticks; // from previous call.
    uint32_t mark_new;
    uint32_t mark_prev;
    uint8_t  countflag_8t = 0U;

    if (systick_inst == NULL)
    {
        delta_ticks = PRJ_UTIL_SYSTICK_NA;
    }
    else
    {
        // Getting a new systick mark in ticks.
        mark_new = SYS_Tick_Instance->CVR;
        mark_prev = systick_inst->time_mark_tick;
        systick_inst->time_mark_tick = mark_new;

        // To prevent overstepping
        if (mark_prev <= mark_new)
        /*! timer oversteps -> next period. */
        {
            countflag_8t = prj_util_systick_countflag();

            if (countflag_8t != 0U)
            {
                prj_util_systick_increase_systick_overflow_counter(systick_inst);
            }

            delta_ticks = PRJ_UTIL_SYSTICK_PERIOD_PRECISE - mark_new + mark_prev;
        }
        else if (mark_new == 0U)
        /*! special case when counter == 0U. */
        {
            countflag_8t = prj_util_systick_countflag();

            if (countflag_8t != 0U)
            {
                prj_util_systick_increase_systick_overflow_counter(systick_inst);
            }

            delta_ticks = mark_prev - mark_new;
        }
        else
        /*! same period. */
        {
            delta_ticks = mark_prev - mark_new;
        }
    }

    return delta_ticks;
}

uint32_t prj_util_systick_delta_mark_in_us (prj_util_systick_t *systick_inst)
{
    uint32_t delta_ticks;
    uint32_t delta_us;

    if (systick_inst == NULL)
    {
        delta_us = PRJ_UTIL_SYSTICK_NA;
    }
    else
    {
        // Getting a number of ticks after timer wrap.
        delta_ticks = prj_util_systick_delta_mark_in_tick (systick_inst);

        delta_us = (delta_ticks / PRJ_UTIL_SYSTICK_TICKS_IN_US);
    }

    return delta_us;
}

uint8_t prj_util_systick_countflag (void)
{
    uint32_t countflag = SYS_Tick_Instance->CSR & S32_SysTick_CSR_COUNTFLAG_MASK;
    countflag = countflag >> S32_SysTick_CSR_COUNTFLAG_SHIFT;

    return (uint8_t) countflag;
}

inline void prj_util_systick_increase_systick_overflow_counter (prj_util_systick_t *systick_inst)
{
    systick_overflow_counter.overflow_count += PRJ_UTIL_SYSTICK_PERIOD_IN_MS;
}

uint32_t prj_util_systick_get_systick_overflow_counter (void)
{
    return systick_overflow_counter.overflow_count;
}

uint32_t prj_util_systick_get_global_time_in_ms (prj_util_systick_t *systick_inst)
{
    uint32_t global_time_in_ms = 0U;
    uint32_t delta_ticks = 0U;

    //////////////////

    systick_inst->accum_tick += prj_util_systick_delta_mark_in_tick (systick_inst);

    if (systick_inst->accum_tick >= PRJ_UTIL_SYSTICK_PERIOD_PRECISE)
    /*! Overflow. */
    {
        systick_inst->accum_tick -= PRJ_UTIL_SYSTICK_PERIOD_PRECISE;
    }

    /*! Periods are added. */
    global_time_in_ms = systick_overflow_counter.overflow_count;

    /*! Delta in ticks is added. */
    if (systick_inst->tick_offset >= systick_inst->accum_tick)
    {
        delta_ticks = systick_inst->tick_offset - systick_inst->accum_tick;
        global_time_in_ms -= (delta_ticks / PRJ_UTIL_SYSTICK_TICKS_IN_MS);
    }
    else
    {
        delta_ticks = systick_inst->accum_tick - systick_inst->tick_offset;
        global_time_in_ms += (delta_ticks / PRJ_UTIL_SYSTICK_TICKS_IN_MS);
    }

    //////////////////

    /* delta_ticks = prj_util_systick_delta_mark_in_tick (systick_inst);

    global_time_in_ms = systick_overflow_counter.overflow_count;
    global_time_in_ms += (delta_ticks / PRJ_UTIL_SYSTICK_TICKS_IN_MS); */

    return global_time_in_ms;
}

/***************************************************************************************************
 * STATIC
 **************************************************************************************************/

/***************************************************************************************************
 * EOF
 **************************************************************************************************/
