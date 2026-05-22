/*
 * mcp3551.h
 *
 *  Created on: Jan 15, 2026
 *      Author: RnD-Evteam1
 */

#ifndef INC_MCP3551_H_
#define INC_MCP3551_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int32_t mcp3551_read(void);
int32_t mcp3551_mV(int32_t adc_value, int32_t vref_mV);

#ifdef __cplusplus
}
#endif


#endif /* INC_MCP3551_H_ */
