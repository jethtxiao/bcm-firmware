#include "type_defns.h"

#ifndef CAPI_BASE_ADDR_H
#define CAPI_BASE_ADDR_H

extern uint32_t plp_millenio_get_bbaddr_kpr4dec(uint8_t quad, uint8_t channel_id, capi_fec_mode_t fec_mode);
extern uint32_t plp_millenio_get_bbaddr_kp4enc(uint8_t quad, capi_fec_mode_t fec_mode);
extern uint32_t plp_millenio_get_bbaddr_kp4dec(uint8_t quad, capi_fec_mode_t fec_mode);

extern uint32_t plp_millenio_get_bbaddr_irq (uint8_t quad);

#endif  /* CAPI_BASE_ADDR_H */
