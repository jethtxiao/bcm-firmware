/**
 *
 * @file    capi_spi_program.c
 * @author  Firmware Team
 * @date    12/11/2017
 * @version 0.2
 *
 * @property
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 *
 * @brief    brief description of the block source file, sequences/flow/etc.
 *
 * @section  description
 *
 */
#include "utils/hr_time.h"
#include "type_defns.h"
#include "access.h"
#include "millenio2_regs_public.h"
#include "millenio2_reg_addr_offset.h"

#include "capi.h"
#include "capi_platform_adaptor.h"
#include "capi_spi_program.h"
#include "capi_cmd_intf.h"
#include "capi_log.h"

extern void wr8_reg_ex(uint32_t address, uint32_t data, uint32_t port);
extern uint32_t rd8_reg_ex(uint32_t address, uint32_t port);
return_result_t plp_millenio_spi_flash_erase_for_upgrade(capi_phy_info_t* phy_info_ptr);

return_result_t _plp_millenio_writereg8(uint32_t addr, uint32_t value, capi_phy_info_t* phy_info_ptr)
{
      CAPI_DEBUG_PRINTF("plp_millenio_writereg8 phy_id:%x addr:%x, value:%x\n", phy_info_ptr->phy_id, addr, value);
      hsip_wr_reg16_(phy_info_ptr, 0x1F000B, 0x1);
      hsip_wr_reg16_(phy_info_ptr, 0x1F0004, 0x0);
      hsip_wr_reg16_(phy_info_ptr, 0x1F0000, addr & 0xffff);
      hsip_wr_reg16_(phy_info_ptr, 0x1F0001, ((addr >> 16) & 0xffff));
      hsip_wr_reg16_(phy_info_ptr, 0x1F0002, value);
      return (RR_SUCCESS);
}

uint32_t _plp_millenio_readreg8(uint32_t addr,  capi_phy_info_t* phy_info_ptr)
{
      uint32_t data = 0;
      CAPI_DEBUG_PRINTF("plp_millenio_readreg8 phy_id:%x\n", phy_info_ptr->phy_id );
      hsip_wr_reg16_(phy_info_ptr, 0x1F0004, 0x0);
      hsip_wr_reg16_(phy_info_ptr, 0x1F0000, addr & 0xffff);
      hsip_wr_reg16_(phy_info_ptr, 0x1F0001, (addr >> 16) & 0xffff);
      ERR_HSIP(data = hsip_rd_reg16_(phy_info_ptr, 0x1F0002));
      CAPI_DEBUG_PRINTF("plp_millenio_readreg8 phy_id:%x addr:%x, value:%x\n", phy_info_ptr->phy_id, addr, data );
      return data;
}

return_result_t plp_millenio_eepprom_write_command_byte(capi_phy_info_t* phy_info_ptr, uint8_t command_id){
    uint32_t reg_val;
    uint32_t retry = 0;
    return_result_t ret = RR_SUCCESS;

    phy_info_ptr->base_addr = 0x00;
    hsip_wr_reg_(phy_info_ptr, 0x21000088, 0x0);

    _plp_millenio_writereg8(0x21000000, command_id, phy_info_ptr);

    do {
        ERR_HSIP(reg_val = hsip_rd_reg_(phy_info_ptr, 0x21000090));
        retry++;
    }
    while (((reg_val&0x4)==0x0) && (retry < 1000));
    if((reg_val&0x4)==0x0)
        ret = RR_ERROR;
    return ret;
}

return_result_t plp_millenio_eepprom_read_status(capi_phy_info_t* phy_info_ptr, uint8_t command_id, uint32_t* status){
    uint32_t reg_val = 0;
    uint32_t retry = 0;

    phy_info_ptr->base_addr = 0;
    hsip_wr_reg_(phy_info_ptr, 0x21000088, 0x1);
    _plp_millenio_writereg8(0x21000000, command_id, phy_info_ptr);
    
    phy_info_ptr->base_addr = SPIF;
    do {
        ERR_HSIP(reg_val =  hsip_rd_reg_(phy_info_ptr, SPIF_STAT));
        retry++;
    }
    while (((reg_val&0x4)==0x0) && (retry < 1000));

    if ((reg_val&0x4)==0x0) 
        return RR_ERROR;

    phy_info_ptr->base_addr = 0x00;
    *status = _plp_millenio_readreg8(SPIF_RFIFO_BASE, phy_info_ptr);
    return RR_SUCCESS;
}

return_result_t plp_millenio_eepprom_write_command_word(capi_phy_info_t* phy_info_ptr, uint32_t command_id){
     
     phy_info_ptr->base_addr = SPIF;
     hsip_wr_reg_(phy_info_ptr, SPIF_RLEN, 0x0);
     hsip_wr_reg_(phy_info_ptr, SPIF_WFIFO_BASE, command_id);

     return (RR_SUCCESS);
}

/* for 81724 boot_en dip switch need to be enabled */
return_result_t plp_millenio_spi_eeprom_ready(capi_phy_info_t* phy_info_ptr) {
    uint16_t rd_val = 0;
    uint32_t reg_val = 0;       
    return_result_t ret = RR_SUCCESS;
    capi_phy_info_t local_phy_info;
    uint32_t pkg_id = 0;
    uint32_t phy_num = 0;
    uint32_t i =0;

    memset(&local_phy_info, 0, sizeof(capi_phy_info_t));
    memcpy(&local_phy_info, phy_info_ptr, sizeof(capi_phy_info_t));

    local_phy_info.base_addr = OCTAL_TOP_REGS;
    
    pkg_id = plp_millenio_util_get_package_id(&local_phy_info);

    if((pkg_id==0x81724) ||(pkg_id==0x81356)) {
        phy_num = 4;
    }
    else {
        phy_num = 2;
    }
   

    for (i = 0; i < phy_num; i++){
        local_phy_info.base_addr = MGT;
        local_phy_info.phy_id = phy_info_ptr->phy_id + i;
        hsip_wr_reg_(&local_phy_info, PCR_RST_CTR, 0x3);
        hsip_wr_field_(&local_phy_info, COM_COM_CTRL, BOOT_EN_OUT, 0x0);   

        /* hsip_wr_field_(&local_phy_info, PCR_RST_CTR, SPIF_SRST_EN, 0x1);  */
        ERR_HSIP(rd_val = (uint16_t) hsip_rd_reg_(&local_phy_info, PCR_RST_CTR)); /* NOTE DONT DO JUST SIMPLE RMW for SPIF_SRST_EN */
        rd_val = (rd_val & 0xFFCF) | 0x10 ;
        hsip_wr_reg_(&local_phy_info, PCR_RST_CTR, rd_val);

        hsip_wr_field_(&local_phy_info, COM_COM_CTRL, BOOT_EN_OVREN, 0x0);

        local_phy_info.base_addr = OCTAL_TOP_REGS;
        hsip_wr_field_(&local_phy_info, GP0_FW_GP_REGS0_63_REG, BOOTEN_IN_SEL, 0x0);   

    }

    if(pkg_id==0x81724){
        local_phy_info.phy_id = phy_info_ptr->phy_id + phy_num -1;
    }
    else {
        local_phy_info.phy_id = phy_info_ptr->phy_id;

    }



    local_phy_info.base_addr = MGT;

    /* hsip_wr_field_(&local_phy_info, PCR_RST_CTR, SPIF_SRST_EN, 0x0); */
    ERR_HSIP(rd_val = (uint16_t) hsip_rd_reg_(&local_phy_info, PCR_RST_CTR));
    rd_val = rd_val & 0xFFCF;
    hsip_wr_reg_(&local_phy_info, PCR_RST_CTR, rd_val);


    local_phy_info.base_addr = 0;

    hsip_wr_reg_(&local_phy_info, 0x5003c098, 0x83c0);    
    
    local_phy_info.base_addr = SPIF;
    hsip_wr_field_(&local_phy_info, SPIF_CTRL, SPIFEN, 0x0);  
    hsip_wr_field_(&local_phy_info, SPIF_CTRL, SPIFEN, 0x1); 
    
    local_phy_info.base_addr = MGT;
    hsip_wr_field_(&local_phy_info, COM_COM_CTRL, BOOT_EN_OUT, 0x0);   
     
    ret = plp_millenio_eepprom_read_status(&local_phy_info, RDSR, &reg_val);
    if((ret == RR_SUCCESS) && ((reg_val & 0xff) != 0xff))
    {
        CAPI_LOG_INFO("EEPROM is ready:%x", reg_val);
        return RR_SUCCESS;
    }
    else {
        CAPI_LOG_ERROR("EEPROM is not ready:%x", reg_val);
        return RR_ERROR_EEPROM_NOT_READY;
    }
}


/* for 81724 boot_en dip switch need to be enabled */
return_result_t plp_millenio_spi_eeprom_ready_for_upgrade(capi_phy_info_t* phy_info_ptr) {
    uint16_t rd_val = 0;
    uint32_t reg_val = 0;       
    return_result_t ret = RR_SUCCESS;
    capi_phy_info_t local_phy_info;
    uint32_t pkg_id = 0;
    uint32_t phy_num = 0;
    uint32_t i =0;

    memset(&local_phy_info, 0, sizeof(capi_phy_info_t));
    memcpy(&local_phy_info, phy_info_ptr, sizeof(capi_phy_info_t));

    local_phy_info.base_addr = OCTAL_TOP_REGS;
    
    pkg_id = plp_millenio_util_get_package_id(&local_phy_info);

    if((pkg_id==0x81724) ||(pkg_id==0x81356)) {
        phy_num = 4;
    }
    else {
        phy_num = 2;
    }
   

    for (i = 0; i < phy_num/2; i++){
        local_phy_info.base_addr = MGT;
        local_phy_info.phy_id = phy_info_ptr->phy_id + i ;
        
        hsip_wr_field_(&local_phy_info, COM_COM_CTRL, BOOT_EN_OUT, 0x0);   

        /* hsip_wr_field_(&local_phy_info, PCR_RST_CTR, SPIF_SRST_EN, 0x1);  */
        ERR_HSIP(rd_val = (uint16_t) hsip_rd_reg_(&local_phy_info, PCR_RST_CTR)); /* NOTE DONT DO JUST SIMPLE RMW for SPIF_SRST_EN */
        rd_val = (rd_val & 0xFFCF) | 0x10 ;
        hsip_wr_reg_(&local_phy_info, PCR_RST_CTR, rd_val);

        hsip_wr_field_(&local_phy_info, COM_COM_CTRL, BOOT_EN_OVREN, 0x0);

        local_phy_info.base_addr = OCTAL_TOP_REGS;
        hsip_wr_field_(&local_phy_info, GP0_FW_GP_REGS0_63_REG, BOOTEN_IN_SEL, 0x0);   

    }

    if(pkg_id==0x81724){
        local_phy_info.phy_id = phy_info_ptr->phy_id + phy_num -1;
    }
    else {
        local_phy_info.phy_id = phy_info_ptr->phy_id;

    }



    local_phy_info.base_addr = MGT;

    /* hsip_wr_field_(&local_phy_info, PCR_RST_CTR, SPIF_SRST_EN, 0x0); */
    ERR_HSIP(rd_val = (uint16_t) hsip_rd_reg_(&local_phy_info, PCR_RST_CTR));
    rd_val = rd_val & 0xFFCF;
    hsip_wr_reg_(&local_phy_info, PCR_RST_CTR, rd_val);


    local_phy_info.base_addr = 0;

    hsip_wr_reg_(&local_phy_info, 0x5003c098, 0x83c0);    
    
    local_phy_info.base_addr = SPIF;
    hsip_wr_field_(&local_phy_info, SPIF_CTRL, SPIFEN, 0x0);  
    hsip_wr_field_(&local_phy_info, SPIF_CTRL, SPIFEN, 0x1); 
    
    local_phy_info.base_addr = MGT;
    hsip_wr_field_(&local_phy_info, COM_COM_CTRL, BOOT_EN_OUT, 0x0);   
     
    ret = plp_millenio_eepprom_read_status(&local_phy_info, RDSR, &reg_val);
    if((ret == RR_SUCCESS) && ((reg_val & 0xff) != 0xff))
    {
        CAPI_LOG_INFO("EEPROM is ready:%x", reg_val);
        return RR_SUCCESS;
    }
    else {
        CAPI_LOG_ERROR("EEPROM is not ready:%x", reg_val);
        return RR_ERROR_EEPROM_NOT_READY;
    }
}


return_result_t _plp_millenio_capi_fw_upgrade(capi_phy_info_t* phy_info_ptr,
    const uint32_t* wholeimage_spi_ptr, uint32_t whole_size)
{

    uint32_t data_write = 0;
    uint32_t i = 0;
    return_result_t ret = RR_SUCCESS;
    uint32_t counter = 0;
    uint32_t j =0;
    uint32_t image_read_size =0;
    uint32_t pkg_id = 0x0;
    uint32_t num_of_phy = 0;
    uint32_t original_phy_id = phy_info_ptr->phy_id;
    uint32_t block_size =0;
    uint32_t buffer_id, block_id;
    uint32_t next_buffer_id, next_block_id;
    uint32_t buffer_location[2];
    uint32_t buffer_status[2];
    chip_top_spi_program_buffer_status_t chip_top_spi_program_buffer_status;
    chip_top_spi_program_command_t chip_top_spi_program_command;
    uint32_t jid;
    uint8_t dev_id[3] = {0};
    uint8_t phy_num = 0;


    ret = plp_millenio_spi_eeprom_ready_for_upgrade(phy_info_ptr);
    if(ret!=RR_SUCCESS) return RR_ERROR;
    original_phy_id = phy_info_ptr->phy_id;
    phy_info_ptr->base_addr = OCTAL_TOP_REGS;
    pkg_id = plp_millenio_util_get_package_id(phy_info_ptr);


    block_size = CHIP_TOP_SPI_BLOCK_SIZE;
    buffer_location[0] = CHIP_TOP_SPI_BUFFER1_LOCATION;
    buffer_location[1] = CHIP_TOP_SPI_BUFFER2_LOCATION;
    buffer_status[0] = CHIP_TOP_SPI_PROGRAM_BUFFER_1_STATUS_REG;
    buffer_status[1] = CHIP_TOP_SPI_PROGRAM_BUFFER_2_STATUS_REG;

    phy_info_ptr->base_addr = 0x00;
    hsip_wr_reg_(phy_info_ptr,CHIP_TOP_SPI_PROGRAM_BLOCK_SIZE_REG, block_size);
    hsip_wr_reg_(phy_info_ptr, CHIP_TOP_SPI_PROGRAM_BUFFER_1_LOCATION_REG, buffer_location[0]); 
    hsip_wr_reg_(phy_info_ptr, CHIP_TOP_SPI_PROGRAM_BUFFER_2_LOCATION_REG, buffer_location[1]);

    if((pkg_id == 0x81724)||(pkg_id == 0x81356)){
        num_of_phy  = 4;
    }
    else {
        num_of_phy  = 2;
    }

    for (phy_num = 0; phy_num <  num_of_phy; phy_num++){
        phy_info_ptr->base_addr = SPIF;
        phy_info_ptr->phy_id = original_phy_id + phy_num;
        hsip_wr_field_(phy_info_ptr, COM_COM_CTRL, BOOT_EN_OUT, 0x0);
        hsip_wr_field_(phy_info_ptr,  SPIF_CTRL, SPIFEN, 0x0);
    }

    
    if(pkg_id==0x81724){      
        phy_info_ptr->phy_id = original_phy_id + num_of_phy -1;
    }
    else {
        phy_info_ptr->phy_id = original_phy_id;
    }
  
    
    phy_info_ptr->base_addr = 0x00;
    hsip_wr_reg_(phy_info_ptr, 0x40001080, 0x0);
    hsip_wr_reg_(phy_info_ptr, 0x5003c098, 0x83c0);


    phy_info_ptr->base_addr = SPIF;
    hsip_wr_field_(phy_info_ptr,  SPIF_CTRL, SPIFEN, 0x1);

    plp_millenio_read_flash_device_id(phy_info_ptr, dev_id);
    jid = dev_id[0]<<16 | dev_id[1]<<8 | dev_id[2];
    CAPI_DEBUG_PRINTF("vendor id :%x\n", jid);
    if (jid == SST25WF040 || jid == MX25R2035F || jid == MX25U4033E) {
        plp_millenio_spi_flash_erase_for_upgrade(phy_info_ptr); 
        ret = plp_millenio_spi_flash_rdsr_poll(phy_info_ptr, 15000, 0);
        if (ret) {
            CAPI_LOG_ERROR("plp_millenio_spi_flash_erase timeout!!\n");
            return ret;
        }

    }

    phy_info_ptr->base_addr = SPIF;
    hsip_wr_field_(phy_info_ptr,  SPIF_CTRL, SPIFEN, 0x0);
   
    phy_info_ptr->base_addr = 0x00;
  
    CAPI_DEBUG_PRINTF("whole_size :%x\n", whole_size);
    
    for (j = 0 ; j < whole_size/block_size ; j++) 
    {

         buffer_id = j%2;
         block_id = j;
       
         image_read_size = block_size/4;
        
         if(j==0) {
             for (i = 0; i < image_read_size; i++) {
                phy_info_ptr->base_addr = 0x00;
                data_write = wholeimage_spi_ptr[i+block_id*(block_size/4)];
                hsip_wr_reg_(phy_info_ptr, (buffer_location[buffer_id] + i * 4), data_write);
              }
         }
       
         phy_info_ptr->base_addr = SPIF;
         hsip_wr_field_(phy_info_ptr, SPIF_CTRL, SPIFEN, 0x1);
         phy_info_ptr->base_addr = MGT;
         hsip_wr_field_(phy_info_ptr, COM_COM_CTRL, BOOT_EN_OUT, 0x0);
       
        
         chip_top_spi_program_command.words = 0;
         chip_top_spi_program_command.fields.block_id = block_id;
         chip_top_spi_program_command.fields.buffer_id = buffer_id;
         chip_top_spi_program_command.fields.command_change = 0x1;

         chip_top_spi_program_buffer_status.words = 0;
         chip_top_spi_program_buffer_status.fields.data_ready = 0x1;
         
         phy_info_ptr->base_addr = 0x00;
         hsip_wr_reg_(phy_info_ptr, buffer_status[buffer_id], chip_top_spi_program_buffer_status.words );
         hsip_wr_reg_(phy_info_ptr, CHIP_TOP_SPI_PROGRAM_COMMAND_REG, chip_top_spi_program_command.words );

         counter = 0;

         /* poll command change =0? */
          do {
            phy_info_ptr->base_addr = 0;
            ERR_HSIP(chip_top_spi_program_command.words = hsip_rd_reg_(phy_info_ptr, CHIP_TOP_SPI_PROGRAM_COMMAND_REG)); 
            counter++;

            plp_millenio_delay_ms(1);

         } while ((( chip_top_spi_program_command.fields.command_change) != 0) && (counter < 30000));

          if(chip_top_spi_program_command.fields.command_change !=0) {
              CAPI_LOG_ERROR("Upgrade failed: Looks like the FW you are trying to upgrade to is already present in the EEPROM.\nchip_top_spi_program_command.fields.command_change = %d \n", chip_top_spi_program_command.fields.command_change);
              return (RR_ERROR);
          }
         /* fill the other buffer */
         next_buffer_id = (buffer_id +1) %2;
         next_block_id = block_id +1;
        
         for (i = 0; i < image_read_size; i++) {
                phy_info_ptr->base_addr = 0x00;
                data_write = wholeimage_spi_ptr[i+next_block_id*(block_size/4)];
                hsip_wr_reg_(phy_info_ptr, (buffer_location[next_buffer_id] + i * 4), data_write);
         }
         
          counter = 0;
         do {
            phy_info_ptr->base_addr = 0;
            ERR_HSIP(chip_top_spi_program_buffer_status.words = hsip_rd_reg_(phy_info_ptr, buffer_status[buffer_id]));
            counter++;

            plp_millenio_delay_ms(1);

         } while (((chip_top_spi_program_buffer_status.fields.data_ready) != 0) && (counter < 30000));
         if((chip_top_spi_program_buffer_status.fields.data_ready!=0)|| (chip_top_spi_program_buffer_status.fields.result!=1)){
              CAPI_LOG_ERROR("Upgrade failed result:%x, data_ready:%x\n", chip_top_spi_program_buffer_status.fields.result, chip_top_spi_program_buffer_status.fields.data_ready);
              return (RR_ERROR);

         }
    }
   
           
     phy_info_ptr->phy_id = original_phy_id ;
    return ret;
}

return_result_t plp_millenio_read_flash_device_id(capi_phy_info_t* phy_info_ptr_in, uint8_t* fid)
{
    uint32_t retry = 0;
    uint32_t reg_val_depth, i;
    capi_phy_info_t phy_info, *phy_info_ptr=&phy_info;
    memcpy(&phy_info, phy_info_ptr_in, sizeof(phy_info));

    phy_info_ptr->base_addr = SPIF;
    hsip_wr_reg_(phy_info_ptr, SPIF_RLEN, RDID_LEN);
    phy_info_ptr->base_addr = 0;
    _plp_millenio_writereg8(SPIF_WFIFO_BASE, RDID, phy_info_ptr);
    phy_info_ptr->base_addr = SPIF;
    do {
        ERR_HSIP(reg_val_depth = hsip_rd_reg_(phy_info_ptr, SPIF_RFIFO_DEPTH));
        retry++;
    } while ((reg_val_depth != RDID_LEN) && (retry < 100));

    if (reg_val_depth != RDID_LEN)
        return RR_ERROR;
    phy_info_ptr->base_addr = 0;
    for (i=0; i<RDID_LEN; i++)
        *fid++ = _plp_millenio_readreg8(SPIF_WFIFO_BASE, phy_info_ptr);
    return RR_SUCCESS;
}

/* polls spi falsh rdsr for each action with specified polling counts, and expected value) */
return_result_t plp_millenio_spi_flash_rdsr_poll(capi_phy_info_t* phy_info_ptr, uint32_t max_count, uint32_t expect_value)
{
    uint32_t cnt1 = 0, cnt2, rdata1, rdata2;
    hsip_wr_reg_(phy_info_ptr, SPIF_RLEN, 1);
    do {
        phy_info_ptr->base_addr = 0;
        _plp_millenio_writereg8(SPIF_WFIFO_BASE, RDSR, phy_info_ptr);
        phy_info_ptr->base_addr = SPIF;
        plp_millenio_delay_ms(1);
        cnt2 = 0;
        do {
            ERR_HSIP(rdata1 = hsip_rd_reg_(phy_info_ptr, SPIF_RFIFO_DEPTH));
            plp_millenio_delay_ms(1);
        } while ((rdata1 < 1) && (cnt2++ < 100));
        if (cnt2 >= 100)
            return RR_ERROR;
        phy_info_ptr->base_addr = 0;
        rdata1 = _plp_millenio_readreg8(SPIF_WRFIFO + SPIF, phy_info_ptr);
        phy_info_ptr->base_addr = SPIF;
        plp_millenio_delay_ms(1);
        cnt2 = 0;
        do {
            ERR_HSIP(rdata2 = hsip_rd_reg_(phy_info_ptr, SPIF_STAT));
            plp_millenio_delay_ms(1);
        } while (((rdata2 & 0x4) != 4) && (cnt2++ < 100));
    } while ((rdata1 != expect_value) && (cnt1++ < max_count));
    if (cnt1 >= max_count)
        return RR_ERROR;
    else
        return RR_SUCCESS;
}

return_result_t plp_millenio_spi_flash_erase(capi_phy_info_t* phy_info_ptr)
{
    unsigned int rdata, rdata2, wdata;
    uint8_t phy_num = 0;
    uint32_t pkg_id = 0;
    uint32_t num_of_phy = 0;
    uint32_t original_phy_id = phy_info_ptr->phy_id;
    return_result_t return_result;

    phy_info_ptr->base_addr = OCTAL_TOP_REGS;
    phy_info_ptr->phy_id = 0x0;
    /* determine the number of phys to be reset */
    pkg_id = plp_millenio_util_get_package_id(phy_info_ptr);

    if ((pkg_id == 0x81724) || (pkg_id == 0x81356)) {
        num_of_phy = 4;
    } else {
        num_of_phy = 2;
    }

    phy_info_ptr->base_addr = MGT;

    for (phy_num = 0; phy_num < num_of_phy; phy_num++) {
        phy_info_ptr->phy_id = original_phy_id + phy_num;

        hsip_wr_reg_(phy_info_ptr, PCR_RST_CTR, 0x3);
    }
    phy_info_ptr->phy_id = original_phy_id;

    hsip_wr_reg_(phy_info_ptr, COM_COM_CTRL, 0x18);

    phy_info_ptr->base_addr = SPIF;
    ERR_HSIP(rdata = hsip_rd_reg_(phy_info_ptr, SPIF_CTRL));
    hsip_wr_reg_(phy_info_ptr, SPIF_CTRL, rdata & 0xfe);

    ERR_HSIP(rdata = hsip_rd_reg_(phy_info_ptr, SPIF_CTRL));
    hsip_wr_reg_(phy_info_ptr, SPIF_CTRL, rdata | 0x1);

    do {
        ERR_HSIP(rdata2 = hsip_rd_reg_(phy_info_ptr, SPIF_STAT));
    } while ((rdata2 & 0x4) != 4);

    /* write enable */
    hsip_wr_reg_(phy_info_ptr, SPIF_RLEN, 0);
    wdata = WREN;
    phy_info_ptr->base_addr = 0;
    _plp_millenio_writereg8(SPIF_WFIFO_BASE, wdata, phy_info_ptr);
    phy_info_ptr->base_addr = SPIF;
    do {
        ERR_HSIP(rdata2 = hsip_rd_reg_(phy_info_ptr, SPIF_STAT));
    } while ((rdata2 & 0x4) != 4);
    return_result = plp_millenio_spi_flash_rdsr_poll(phy_info_ptr, 100, 2);
    if (return_result != RR_SUCCESS) return return_result;
    /* clear write status */
    hsip_wr_reg_(phy_info_ptr, SPIF_RLEN, 0);
    wdata = WRSR;
    phy_info_ptr->base_addr = 0;
    _plp_millenio_writereg8(SPIF_WFIFO_BASE, wdata, phy_info_ptr);
    phy_info_ptr->base_addr = SPIF;
    do {
        ERR_HSIP(rdata2 = hsip_rd_reg_(phy_info_ptr, SPIF_STAT));
    } while ((rdata2 & 0x4) != 4);
    /* for macronix, expected value =2 */
    return_result = plp_millenio_spi_flash_rdsr_poll(phy_info_ptr, 100, 2);
    if (return_result != RR_SUCCESS) return return_result;
    /* write enable */
    hsip_wr_reg_(phy_info_ptr, SPIF_RLEN, 0);
    wdata = WREN;
    phy_info_ptr->base_addr = 0;
    _plp_millenio_writereg8(SPIF_WFIFO_BASE, wdata, phy_info_ptr);
    phy_info_ptr->base_addr = SPIF;
    do {
        ERR_HSIP(rdata2 = hsip_rd_reg_(phy_info_ptr, SPIF_STAT));
    } while ((rdata2 & 0x4) != 4);
    return_result = plp_millenio_spi_flash_rdsr_poll(phy_info_ptr, 100, 2);
    if (return_result != RR_SUCCESS) return return_result;
    /* Chip erase */
    hsip_wr_reg_(phy_info_ptr, SPIF_RLEN, 0);
    wdata = CHIP_ERASE;
    phy_info_ptr->base_addr = 0;
    _plp_millenio_writereg8(SPIF_WFIFO_BASE, wdata, phy_info_ptr);
    phy_info_ptr->base_addr = SPIF;
    do {
        ERR_HSIP(rdata2 = hsip_rd_reg_(phy_info_ptr, SPIF_STAT));
    } while ((rdata2 & 0x4) != 4);
    return RR_SUCCESS;
}

return_result_t plp_millenio_spi_flash_erase_for_upgrade(capi_phy_info_t* phy_info_ptr)
{
    unsigned int rdata, rdata2, wdata;
    /*uint32_t pkg_id = 0;
    uint32_t num_of_phy = 0;*/
    uint32_t original_phy_id = phy_info_ptr->phy_id;
    return_result_t return_result;

    phy_info_ptr->base_addr = OCTAL_TOP_REGS;
    phy_info_ptr->phy_id = 0x0;
    /* determine the number of phys to be reset */
    /**
    pkg_id = plp_millenio_util_get_package_id(phy_info_ptr);

    if ((pkg_id == 0x81724) || (pkg_id == 0x81356)) {
        num_of_phy = 4;
    } else {
        num_of_phy = 2;
    }
    **/

    phy_info_ptr->phy_id = original_phy_id;

    hsip_wr_reg_(phy_info_ptr, COM_COM_CTRL, 0x18);

    phy_info_ptr->base_addr = SPIF;
    ERR_HSIP(rdata = hsip_rd_reg_(phy_info_ptr, SPIF_CTRL));
    hsip_wr_reg_(phy_info_ptr, SPIF_CTRL, rdata & 0xfe);

    ERR_HSIP(rdata = hsip_rd_reg_(phy_info_ptr, SPIF_CTRL));
    hsip_wr_reg_(phy_info_ptr, SPIF_CTRL, rdata | 0x1);

    do {
        ERR_HSIP(rdata2 = hsip_rd_reg_(phy_info_ptr, SPIF_STAT));
    } while ((rdata2 & 0x4) != 4);

    /* write enable */
    hsip_wr_reg_(phy_info_ptr, SPIF_RLEN, 0);
    wdata = WREN;
    phy_info_ptr->base_addr = 0;
    _plp_millenio_writereg8(SPIF_WFIFO_BASE, wdata, phy_info_ptr);
    phy_info_ptr->base_addr = SPIF;
    do {
        ERR_HSIP(rdata2 = hsip_rd_reg_(phy_info_ptr, SPIF_STAT));
    } while ((rdata2 & 0x4) != 4);
    return_result = plp_millenio_spi_flash_rdsr_poll(phy_info_ptr, 100, 2);
    if (return_result != RR_SUCCESS) return return_result;
    /* clear write status */
    hsip_wr_reg_(phy_info_ptr, SPIF_RLEN, 0);
    wdata = WRSR;
    phy_info_ptr->base_addr = 0;
    _plp_millenio_writereg8(SPIF_WFIFO_BASE, wdata, phy_info_ptr);
    phy_info_ptr->base_addr = SPIF;
    do {
        ERR_HSIP(rdata2 = hsip_rd_reg_(phy_info_ptr, SPIF_STAT));
    } while ((rdata2 & 0x4) != 4);
    /* for macronix, expected value =2 */
    return_result = plp_millenio_spi_flash_rdsr_poll(phy_info_ptr, 100, 2);
    if (return_result != RR_SUCCESS) return return_result;
    /* write enable */
    hsip_wr_reg_(phy_info_ptr, SPIF_RLEN, 0);
    wdata = WREN;
    phy_info_ptr->base_addr = 0;
    _plp_millenio_writereg8(SPIF_WFIFO_BASE, wdata, phy_info_ptr);
    phy_info_ptr->base_addr = SPIF;
    do {
        ERR_HSIP(rdata2 = hsip_rd_reg_(phy_info_ptr, SPIF_STAT));
    } while ((rdata2 & 0x4) != 4);
    return_result = plp_millenio_spi_flash_rdsr_poll(phy_info_ptr, 100, 2);
    if (return_result != RR_SUCCESS) return return_result;
    /* Chip erase */
    hsip_wr_reg_(phy_info_ptr, SPIF_RLEN, 0);
    wdata = CHIP_ERASE;
    phy_info_ptr->base_addr = 0;
    _plp_millenio_writereg8(SPIF_WFIFO_BASE, wdata, phy_info_ptr);
    phy_info_ptr->base_addr = SPIF;
    do {
        ERR_HSIP(rdata2 = hsip_rd_reg_(phy_info_ptr, SPIF_STAT));
    } while ((rdata2 & 0x4) != 4);
    return RR_SUCCESS;
}

