/**
 * @file      example_options.h
 *
 * @brief     User options to be used in example applications
 *
 * The Clear BSD License
 * Copyright Semtech Corporation 2021. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted (subject to the limitations in the disclaimer
 * below) provided that the following conditions are met:
 *     * Redistributions of source code must retain the above copyright
 *       notice, this list of conditions and the following disclaimer.
 *     * Redistributions in binary form must reproduce the above copyright
 *       notice, this list of conditions and the following disclaimer in the
 *       documentation and/or other materials provided with the distribution.
 *     * Neither the name of the Semtech corporation nor the
 *       names of its contributors may be used to endorse or promote products
 *       derived from this software without specific prior written permission.
 *
 * NO EXPRESS OR IMPLIED LICENSES TO ANY PARTY'S PATENT RIGHTS ARE GRANTED BY
 * THIS LICENSE. THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND
 * CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT
 * NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A
 * PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL SEMTECH CORPORATION BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef EXAMPLE_OPTIONS_H
#define EXAMPLE_OPTIONS_H

#ifdef __cplusplus
extern "C" {
#endif
/*
 * -----------------------------------------------------------------------------
 * --- DEPENDENCIES ------------------------------------------------------------
 */

#include <stdint.h>   // C99 types
#include <stdbool.h>  // bool type

#include "smtc_modem_api.h"

/*
 * -----------------------------------------------------------------------------
 * --- PUBLIC CONSTANTS --------------------------------------------------------
 */
#ifdef USE_RELAY_RX

#ifdef KHURAM_DEVICE
//Khuram Relay rx device
#define USER_LORAWAN_DEVICE_EUI                        	\
    {                                                  	\
		0x12, 0x54, 0x87, 0x45, 0xFD, 0xDF, 0xFD, 0x56		\
    }
#define USER_LORAWAN_JOIN_EUI                          \
    {                                                  \
		0x12, 0x54, 0x87, 0x45, 0xFD, 0xDF, 0xFD, 0x57 \
    }
#define USER_LORAWAN_GEN_APP_KEY                                                                       	\
    {                                                                                                  	\
	0x67, 0x75, 0x0F, 0x09, 0x20, 0xA6, 0xE5, 0x44, 0xFB, 0x31, 0x36, 0x5C, 0x89, 0x5A, 0x16, 0xDF 		\
    }
#define USER_LORAWAN_APP_KEY                                                                           	\
    {                                                                                                  	\
	0x67, 0x75, 0x0F, 0x09, 0x20, 0xA6, 0xE5, 0x44, 0xFB, 0x31, 0x36, 0x5C, 0x89, 0x5A, 0x16, 0xDF 		\
    }


#endif

#ifdef MATHIAS_DEVICE
//mathias credentials for the relay device
#define  USER_LORAWAN_JOIN_EUI                        	\
    {                                                  	\
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00		\
    }
#define USER_LORAWAN_DEVICE_EUI                          \
    {                                                  \
	0x70, 0xB3, 0xD5, 0x7E, 0xD0, 0x07, 0x49, 0x0B 		\
    }
#define USER_LORAWAN_GEN_APP_KEY   \
    {                                                                                                  	\
	0x7C, 0x2E, 0x5F, 0x18, 0x5E, 0xC4, 0xCD, 0x1D, 0xA6, 0x4A, 0xB5, 0xC8, 0xF7, 0x5B, 0xB5, 0x4F 		\
    }
#define USER_LORAWAN_APP_KEY                                                                           	\
    {                                                                                                  	\
	0x7C, 0x2E, 0x5F, 0x18, 0x5E, 0xC4, 0xCD, 0x1D, 0xA6, 0x4A, 0xB5, 0xC8, 0xF7, 0x5B, 0xB5, 0x4F 		\
    }

#endif//MATHIAS_DEVICE

#else//if the TX feature is selected

#ifdef KHURAM_DEVICE
/**
 * @brief LoRaWAN User credentials for Khuram Relay tx device
 */

#define USER_LORAWAN_DEVICE_EUI                        	\
    {                                                  	\
	0x70, 0xB3, 0xD5, 0x7E, 0xD0, 0x07, 0x66, 0x64		\
    }
#define USER_LORAWAN_JOIN_EUI                          \
    {                                                  \
	0x12, 0x34, 0x56, 0x79, 0x68, 0x78, 0x75, 0x43 \
    }
#define USER_LORAWAN_GEN_APP_KEY                                                                       	\
    {                                                                                                  	\
	0xBC, 0x90, 0xAF, 0xA7, 0x0D, 0x0C, 0x63, 0x5C, 0xB2, 0xED, 0xC7, 0x13, 0x8C, 0x7F, 0x48, 0xAE 		\
    }
#define USER_LORAWAN_APP_KEY                                                                           	\
    {                                                                                                  	\
	0xBC, 0x90, 0xAF, 0xA7, 0x0D, 0x0C, 0x63, 0x5C, 0xB2, 0xED, 0xC7, 0x13, 0x8C, 0x7F, 0x48, 0xAE 		\
    }

#endif //KHURAM_DEVICE

#ifdef MATHIAS_DEVICE

//mathias credentials for the end device

#define  USER_LORAWAN_JOIN_EUI                        	\
    {                                                  	\
	0x4B, 0x75, 0xE0, 0x9C, 0xEF, 0x25, 0xB4, 0x97		\
    }
#define USER_LORAWAN_DEVICE_EUI                          \
    {                                                  \
	0xC6, 0xED, 0x76, 0x26, 0xC2, 0xCB, 0xF1, 0xC1 		\
    }
#define USER_LORAWAN_GEN_APP_KEY                                                                       	\
    {                                                                                                  	\
	0x87, 0x1A, 0x27, 0xFC, 0xA0, 0x2E, 0x7E, 0x76, 0x2E, 0x23, 0x1B, 0xD0, 0x7A, 0xB6, 0xA5, 0x6D	\
    }
#define USER_LORAWAN_APP_KEY                                                                           	\
    {                                                                                                 	\
	0x87, 0x1A, 0x27, 0xFC, 0xA0, 0x2E, 0x7E, 0x76, 0x2E, 0x23, 0x1B, 0xD0, 0x7A, 0xB6, 0xA5, 0x6D 		\
    }


#endif

#endif // USE_RELAY_RX



/**
 * @brief Modem Region define
 */
#ifndef MODEM_EXAMPLE_REGION
#if !defined( SX128X )
#if defined(REGION_EU_868)
#define MODEM_EXAMPLE_REGION SMTC_MODEM_REGION_EU_868
#endif
#if defined(REGION_US_915)
#define MODEM_EXAMPLE_REGION SMTC_MODEM_REGION_US_915
#endif
#else
#define MODEM_EXAMPLE_REGION SMTC_MODEM_REGION_WW_2G4
#endif
#endif  // MODEM_EXAMPLE_REGION

#ifdef __cplusplus
}
#endif

#endif  // EXAMPLE_OPTIONS_H

/* --- EOF ------------------------------------------------------------------ */
