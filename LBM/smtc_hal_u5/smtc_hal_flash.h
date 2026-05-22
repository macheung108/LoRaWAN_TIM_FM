/*!
 * \file      smtc_hal_flash.h
 *
 * \brief     FLASH Hardware Abstraction Layer definition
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
#ifndef __SMTC_HAL_FLASH_H__
#define __SMTC_HAL_FLASH_H__

#ifdef __cplusplus
extern "C" {
#endif

/*
 * -----------------------------------------------------------------------------
 * --- DEPENDENCIES ------------------------------------------------------------
 */

#include <stdint.h>   // C99 types
#include <stdbool.h>  // bool type

/*
 * -----------------------------------------------------------------------------
 * --- PUBLIC MACROS -----------------------------------------------------------
 */

/*
 * -----------------------------------------------------------------------------
 * --- PUBLIC CONSTANTS --------------------------------------------------------
 */
#define FLASH_PAGE_NUMBER 64 /* 512 pages available on U575 */
#define FLASH_PAGE_PER_BANK 32

#define FLASH_USER_START_ADDR ADDR_FLASH_PAGE_0 /* Start @ of user Flash area */
#define FLASH_USER_END_ADDR \
    ( FLASH_USER_START_ADDR + ( FLASH_PAGE_NUMBER * ADDR_FLASH_PAGE_SIZE ) - 1 ) /* End @ of user Flash area */

#define ADDR_FLASH_PAGE_SIZE ( ( uint32_t ) 0x00002000 ) /* Size of Page = 8 Kbytes */

#define FLASH_BYTE_EMPTY_CONTENT ( ( uint8_t ) 0xFF )
#define FLASH_PAGE_EMPTY_CONTENT ( ( uint64_t ) 0xFFFFFFFFFFFFFFFF )

#define FLASH_PAGE_ADDR( page ) ( FLASH_USER_START_ADDR + ( ( page ) * ADDR_FLASH_PAGE_SIZE ) )

/* Base address of the Flash s */
#define ADDR_FLASH_PAGE_0 ( ( uint32_t ) 0x08000000 )   /* Base @ of Page 0, 8 Kbytes */
#define ADDR_FLASH_PAGE_1 ( ( uint32_t ) 0x08002000 )   /* Base @ of Page 1, 8 Kbytes */
#define ADDR_FLASH_PAGE_2 ( ( uint32_t ) 0x08004000 )   /* Base @ of Page 2, 8 Kbytes */
#define ADDR_FLASH_PAGE_3 ( ( uint32_t ) 0x08006000 )   /* Base @ of Page 3, 8 Kbytes */
#define ADDR_FLASH_PAGE_4 ( ( uint32_t ) 0x08008000 )   /* Base @ of Page 4, 8 Kbytes */
#define ADDR_FLASH_PAGE_5 ( ( uint32_t ) 0x0800a000 )   /* Base @ of Page 5, 8 Kbytes */
#define ADDR_FLASH_PAGE_6 ( ( uint32_t ) 0x0800c000 )   /* Base @ of Page 6, 8 Kbytes */
#define ADDR_FLASH_PAGE_7 ( ( uint32_t ) 0x0800e000 )   /* Base @ of Page 7, 8 Kbytes */
#define ADDR_FLASH_PAGE_8 ( ( uint32_t ) 0x08010000 )   /* Base @ of Page 8, 8 Kbytes */
#define ADDR_FLASH_PAGE_9 ( ( uint32_t ) 0x08012000 )   /* Base @ of Page 9, 8 Kbytes */
#define ADDR_FLASH_PAGE_10 ( ( uint32_t ) 0x08014000 )  /* Base @ of Page 10, 8 Kbytes */
#define ADDR_FLASH_PAGE_11 ( ( uint32_t ) 0x08016000 )  /* Base @ of Page 11, 8 Kbytes */
#define ADDR_FLASH_PAGE_12 ( ( uint32_t ) 0x08018000 )  /* Base @ of Page 12, 8 Kbytes */
#define ADDR_FLASH_PAGE_13 ( ( uint32_t ) 0x0801a000 )  /* Base @ of Page 13, 8 Kbytes */
#define ADDR_FLASH_PAGE_14 ( ( uint32_t ) 0x0801c000 )  /* Base @ of Page 14, 8 Kbytes */
#define ADDR_FLASH_PAGE_15 ( ( uint32_t ) 0x0801e000 )  /* Base @ of Page 15, 8 Kbytes */
#define ADDR_FLASH_PAGE_16 ( ( uint32_t ) 0x08020000 )  /* Base @ of Page 16, 8 Kbytes */
#define ADDR_FLASH_PAGE_17 ( ( uint32_t ) 0x08022000 )  /* Base @ of Page 17, 8 Kbytes */
#define ADDR_FLASH_PAGE_18 ( ( uint32_t ) 0x08024000 )  /* Base @ of Page 18, 8 Kbytes */
#define ADDR_FLASH_PAGE_19 ( ( uint32_t ) 0x08026000 )  /* Base @ of Page 19, 8 Kbytes */
#define ADDR_FLASH_PAGE_20 ( ( uint32_t ) 0x08028000 )  /* Base @ of Page 20, 8 Kbytes */
#define ADDR_FLASH_PAGE_21 ( ( uint32_t ) 0x0802a000 )  /* Base @ of Page 21, 8 Kbytes */
#define ADDR_FLASH_PAGE_22 ( ( uint32_t ) 0x0802c000 )  /* Base @ of Page 22, 8 Kbytes */
#define ADDR_FLASH_PAGE_23 ( ( uint32_t ) 0x0802e000 )  /* Base @ of Page 23, 8 Kbytes */
#define ADDR_FLASH_PAGE_24 ( ( uint32_t ) 0x08030000 )  /* Base @ of Page 24, 8 Kbytes */
#define ADDR_FLASH_PAGE_25 ( ( uint32_t ) 0x08032000 )  /* Base @ of Page 25, 8 Kbytes */
#define ADDR_FLASH_PAGE_26 ( ( uint32_t ) 0x08034000 )  /* Base @ of Page 26, 8 Kbytes */
#define ADDR_FLASH_PAGE_27 ( ( uint32_t ) 0x08036000 )  /* Base @ of Page 27, 8 Kbytes */
#define ADDR_FLASH_PAGE_28 ( ( uint32_t ) 0x08038000 )  /* Base @ of Page 28, 8 Kbytes */
#define ADDR_FLASH_PAGE_29 ( ( uint32_t ) 0x0803a000 )  /* Base @ of Page 29, 8 Kbytes */
#define ADDR_FLASH_PAGE_30 ( ( uint32_t ) 0x0803c000 )  /* Base @ of Page 30, 8 Kbytes */
#define ADDR_FLASH_PAGE_31 ( ( uint32_t ) 0x0803e000 )  /* Base @ of Page 31, 8 Kbytes */
#define ADDR_FLASH_PAGE_32 ( ( uint32_t ) 0x08040000 )  /* Base @ of Page 32, 8 Kbytes */
#define ADDR_FLASH_PAGE_33 ( ( uint32_t ) 0x08042000 )  /* Base @ of Page 33, 8 Kbytes */
#define ADDR_FLASH_PAGE_34 ( ( uint32_t ) 0x08044000 )  /* Base @ of Page 34, 8 Kbytes */
#define ADDR_FLASH_PAGE_35 ( ( uint32_t ) 0x08046000 )  /* Base @ of Page 35, 8 Kbytes */
#define ADDR_FLASH_PAGE_36 ( ( uint32_t ) 0x08048000 )  /* Base @ of Page 36, 8 Kbytes */
#define ADDR_FLASH_PAGE_37 ( ( uint32_t ) 0x0804a000 )  /* Base @ of Page 37, 8 Kbytes */
#define ADDR_FLASH_PAGE_38 ( ( uint32_t ) 0x0804c000 )  /* Base @ of Page 38, 8 Kbytes */
#define ADDR_FLASH_PAGE_39 ( ( uint32_t ) 0x0804e000 )  /* Base @ of Page 39, 8 Kbytes */
#define ADDR_FLASH_PAGE_40 ( ( uint32_t ) 0x08050000 )  /* Base @ of Page 40, 8 Kbytes */
#define ADDR_FLASH_PAGE_41 ( ( uint32_t ) 0x08052000 )  /* Base @ of Page 41, 8 Kbytes */
#define ADDR_FLASH_PAGE_42 ( ( uint32_t ) 0x08054000 )  /* Base @ of Page 42, 8 Kbytes */
#define ADDR_FLASH_PAGE_43 ( ( uint32_t ) 0x08056000 )  /* Base @ of Page 43, 8 Kbytes */
#define ADDR_FLASH_PAGE_44 ( ( uint32_t ) 0x08058000 )  /* Base @ of Page 44, 8 Kbytes */
#define ADDR_FLASH_PAGE_45 ( ( uint32_t ) 0x0805a000 )  /* Base @ of Page 45, 8 Kbytes */
#define ADDR_FLASH_PAGE_46 ( ( uint32_t ) 0x0805c000 )  /* Base @ of Page 46, 8 Kbytes */
#define ADDR_FLASH_PAGE_47 ( ( uint32_t ) 0x0805e000 )  /* Base @ of Page 47, 8 Kbytes */
#define ADDR_FLASH_PAGE_48 ( ( uint32_t ) 0x08060000 )  /* Base @ of Page 48, 8 Kbytes */
#define ADDR_FLASH_PAGE_49 ( ( uint32_t ) 0x08062000 )  /* Base @ of Page 49, 8 Kbytes */
#define ADDR_FLASH_PAGE_50 ( ( uint32_t ) 0x08064000 )  /* Base @ of Page 50, 8 Kbytes */
#define ADDR_FLASH_PAGE_51 ( ( uint32_t ) 0x08066000 )  /* Base @ of Page 51, 8 Kbytes */
#define ADDR_FLASH_PAGE_52 ( ( uint32_t ) 0x08068000 )  /* Base @ of Page 52, 8 Kbytes */
#define ADDR_FLASH_PAGE_53 ( ( uint32_t ) 0x0806a000 )  /* Base @ of Page 53, 8 Kbytes */
#define ADDR_FLASH_PAGE_54 ( ( uint32_t ) 0x0806c000 )  /* Base @ of Page 54, 8 Kbytes */
#define ADDR_FLASH_PAGE_55 ( ( uint32_t ) 0x0806e000 )  /* Base @ of Page 55, 8 Kbytes */
#define ADDR_FLASH_PAGE_56 ( ( uint32_t ) 0x08070000 )  /* Base @ of Page 56, 8 Kbytes */
#define ADDR_FLASH_PAGE_57 ( ( uint32_t ) 0x08072000 )  /* Base @ of Page 57, 8 Kbytes */
#define ADDR_FLASH_PAGE_58 ( ( uint32_t ) 0x08074000 )  /* Base @ of Page 58, 8 Kbytes */
#define ADDR_FLASH_PAGE_59 ( ( uint32_t ) 0x08076000 )  /* Base @ of Page 59, 8 Kbytes */
#define ADDR_FLASH_PAGE_60 ( ( uint32_t ) 0x08078000 )  /* Base @ of Page 60, 8 Kbytes */
#define ADDR_FLASH_PAGE_61 ( ( uint32_t ) 0x0807a000 )  /* Base @ of Page 61, 8 Kbytes */
#define ADDR_FLASH_PAGE_62 ( ( uint32_t ) 0x0807c000 )  /* Base @ of Page 62, 8 Kbytes */
#define ADDR_FLASH_PAGE_63 ( ( uint32_t ) 0x0807e000 )  /* Base @ of Page 63, 8 Kbytes */
#define ADDR_FLASH_PAGE_64 ( ( uint32_t ) 0x08080000 )  /* Base @ of Page 64, 8 Kbytes */


#define FLASH_OPERATION_MAX_RETRY 4

/*
 * -----------------------------------------------------------------------------
 * --- PUBLIC TYPES ------------------------------------------------------------
 */

/*
 * -----------------------------------------------------------------------------
 * --- PUBLIC FUNCTIONS PROTOTYPES ---------------------------------------------
 */

/*!
 * @brief return the size of one page in flash
 *
 * @return uint16_t
 */
uint16_t hal_flash_get_page_size( );

/*!
 * \brief Erase a given nb page to the FLASH at the specified address.
 *
 * \param[IN] addr FLASH address to start the erase
 * \param[IN] nb_page the number of page to erase.
 * \retval status [SUCCESS, FAIL]
 */
uint8_t hal_flash_erase_page( uint32_t addr, uint8_t nb_page );

/*!
 * \brief Writes the given buffer to the FLASH at the specified address.
 *
 * \param[IN] addr FLASH address to write to
 * \param[IN] buffer Pointer to the buffer to be written.
 * \param[IN] size Size of the buffer to be written.
 * \retval status [Real_size_written, FAIL]
 */
uint32_t hal_flash_write_buffer( uint32_t addr, const uint8_t* buffer, uint32_t size );

/*!
 * \brief Reads the FLASH at the specified address to the given buffer.
 *
 * \param[IN] addr FLASH address to read from
 * \param[OUT] buffer Pointer to the buffer to be written with read data.
 * \param[IN] size Size of the buffer to be read.
 * \retval status [SUCCESS, FAIL]
 */
void hal_flash_read_buffer( uint32_t addr, uint8_t* buffer, uint32_t size );

#if defined( USE_FLASH_READ_MODIFY_WRITE ) || defined( MULTISTACK )
/**
 * @brief Reads a flash page, modify it, erase page and then write it
 *
 * @param [in] addr FLASH address
 * @param [in] buffer Pointer to the buffer to be written.
 * @param [in] size Size of the buffer to be written.
 */
void hal_flash_read_modify_write( uint32_t addr, const uint8_t* buffer, uint32_t size );
#endif  // USE_FLASH_READ_MODIFY_WRITE or MULTISTACK

#ifdef __cplusplus
}
#endif

#endif  // __SMTC_HAL_FLASH_H__

/* --- EOF ------------------------------------------------------------------ */
