/**
 * @file    : prj_util_systick_systime.h
 * @author  : Ivan Tsekhavoi
 * @date    : 0/0/0
 * @warning : redistribution and use in source and binary forms are prohibited.
 *
 * @attention
 *          : Thanks for the Attention!
 *
 * @todo    :
 * 
 * @brief   : System global time util based on the Systick timer utility.
 */

#ifndef prj_util_systick_systime_h
#define prj_util_systick_systime_h

/***************************************************************************************************
 * Includes
 **************************************************************************************************/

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
 * API
 **************************************************************************************************/

/*!
 * @name Initialization.
 * @{
 */

/*!
 * @brief Initialize and configure systime.
 *
 * @return PRJ_SUCCESS if module successfully initialized
 */

prj_status_t prj_util_systick_systime_init (void);

/*! @}*/

/*!
 * @name Get
 * @{
 */

/*!
 * @brief Return system time in milliseconds based on systick.
 *
 * @return System time in ms from the start of the systick.
 */
uint32_t prj_util_systick_systime_get (void);

/*! @}*/

#endif /* prj_util_systick_systime_h */

/***************************************************************************************************
 * EOF
 **************************************************************************************************/
