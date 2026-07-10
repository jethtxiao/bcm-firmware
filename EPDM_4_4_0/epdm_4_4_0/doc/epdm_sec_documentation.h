/*
 * $Copyright: (c) 2020 Broadcom.
 * Broadcom Proprietary and Confidential. All rights reserved.$
 $Id$
 */

/*! \brief bcm_plp_cfye_device_init
 *
 * Initializes a CfyE device instance identified by IntefaceId parameter.
 *
 * API use order:
 *      This function must be executed before any other of the bcm_plp_cfye_*()
 *      functions may be called for this macsec_side.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param init_p (input)
 *      Pointer to a memory location where the device initialization settings
 *      are stored.
 *
 * This function is NOT re-entrant for the same macsec_side.
 * This function is re-entrant for different macsec_side's.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_CFYE_INTERNAL_ERROR : failure
 */
bcm_plp_cfye_status_t bcm_plp_cfye_device_init(char* chip_name, bcm_plp_sec_phy_access_t *pa,
                                               const bcm_plp_cfye_init_t *init_p);

/*! \brief bcm_plp_cfye_device_uninit
 *
 * Uninitializes a CfyE device instance identified by macsec_side parameter.
 *
 * API use order:
 *      This function must be called when the CfyE device for this macsec_side
 *      is no longer needed. After this function is called no other bcm_plp_cfye_*()
 *      functions may be called for this macsec_side except the bcm_plp_cfye_device_init()
 *      function.
 *
 *      Note: Before this function can be called all the Rules, vPorts must be removed.
 *       
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_plp_sec phy access
 *
 * This function is NOT re-entrant for the same macsec_side.
 * This function is re-entrant for different macsec_side's.
 *
 * This function cannot be called concurrently with any other CfyE API function
 * for the same macsec_side.
 * This function can be called concurrently with any other CfyE API function
 * for the different macsec_side.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_CFYE_INTERNAL_ERROR : failure
 */
bcm_plp_cfye_status_t bcm_plp_cfye_device_uninit(char* chip_name, bcm_plp_sec_phy_access_t *pa);

/*! \brief bcm_plp_cfye_vport_add
 *
 * Adds a new vPort (vPort policy) for one classification device instance
 * identified by macsec_side parameter.
 *
 * Note: If a vPort is added for an SA then it must be added to the same SecY
 *       device (macsec_side) where the SA was added via the bcm_plp_secy_sa_add() function.
 *
 * API use order:
 *       A vPort can be added to a classification device instance only after this
 *       device has been initialized via the bcm_plp_cfye_device_init() function.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param vport_handle_p (output)
 *      Pointer to a memory location where where the vPort handle will be stored.
 *
 * @param vport_p (input)
 *      Pointer to a memory location where the data for the vPort is stored.
 *
 * This function is NOT re-entrant for the same vPort of the same macsec_side.
 * This function is re-entrant for different macsec_side's or different vPorts
 * of the same macsec_side.
 *
 * This function can be called concurrently with any other CfyE API
 * function for the same or different macsec_side provided the API use order
 * is followed.
 *
 * If vport_p->sectag_offset is passed in as 0 then this function will
 * use a default value of 12 for vport_p->sectag_offset.
 * i.e. whether vport_p->sectag_offset is set to 0 or 12, the default value of 12
 * is used internally.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_CFYE_INTERNAL_ERROR : failure
 */
bcm_plp_cfye_status_t bcm_plp_cfye_vport_add(char* chip_name, bcm_plp_sec_phy_access_t *pa,
                                             bcm_plp_cfye_vport_handle_t *vport_handle_p,
                                             const bcm_plp_cfye_vport_t *vport_p);

/*! \brief bcm_plp_cfye_vport_remove
 *
 * Removes an already added vPort (vPort policy) from one classification device
 * instance identified by macsec_side parameter.
 *
 * API use order:
 *       A vPort can be removed from a classification device instance only after
 *       this vPort has been added to the device via the bcm_plp_cfye_vport_add()
 *       function.
 *
 *       Before this function can be called all the Rules associated with
 *       this vPort must be removed.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param vport_handle (input)
 *      vPort handle for vPort to be removed.
 *
 * This function is NOT re-entrant for the same vPort of the same macsec_side.
 * This function is re-entrant for different macsec_side's or different vPorts
 * of the same macsec_side.
 *
 * This function cannot be called concurrently with bcm_plp_cfye_rule_add() and
 * bcm_plp_cfye_rule_remove() functions for the same macsec_side.
 * This function can be called concurrently with any other CfyE API
 * function for the same or different macsec_side provided the API use order
 * is followed.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_CFYE_INTERNAL_ERROR : failure
 */
bcm_plp_cfye_status_t bcm_plp_cfye_vport_remove(char* chip_name, bcm_plp_sec_phy_access_t *pa,
                                                const bcm_plp_cfye_vport_handle_t vport_handle);

/*! \brief bcm_plp_cfye_vport_update
 *
 * Updates a vPort (vPort policy) for one classification device instance
 * identified by macsec_side parameter.
 *
 * API use order:
 *       A vPort can be updated for a classification device instance only after
 *       this vPort has been added to the device via the bcm_plp_cfye_vport_add()
 *       function.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param vport_handle (input)
 *      vPort handle for vPort to be updated.
 *
 * @param vport_p (input)
 *      Pointer to a memory location where the data for the vPort is stored.
 *
 * This function is NOT re-entrant for the same vPort of the same macsec_side.
 * This function is re-entrant for different macsec_side's or different vPorts
 * of the same macsec_side.
 *
 * This function can be called concurrently with any other CfyE API
 * function for the same or different macsec_side provided the API use order
 * is followed.
 *
 * If vport_p->sectag_offset is passed in as 0 then this function will
 * use a default value of 12 for vport_p->sectag_offset.
 * i.e. whether vport_p->sectag_offset is set to 0 or 12, the default value of 12
 * is used internally.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_CFYE_INTERNAL_ERROR : failure
 */
bcm_plp_cfye_status_t bcm_plp_cfye_vport_update(char* chip_name, bcm_plp_sec_phy_access_t *pa,
                                                const bcm_plp_cfye_vport_handle_t vport_handle,
                                                const bcm_plp_cfye_vport_t *vport_p);

/*! \brief bcm_plp_cfye_rule_add
 *
 * Adds a new rule for matching a packet to a vPort identified by vport_handle
 * for one classification device instance identified by macsec_side parameter.
 *
 * Note: If a rule is added for a vPort then it must be added to the same
 *       device (macsec_side) where the vPort was added via the bcm_plp_cfye_vport_add()
 *       function.
 *
 * API use order:
 *       A rule can be added to a classification device instance only after
 *       the vPort identified by vport_handle has been added to this device
 *       via the bcm_plp_cfye_vport_add() function.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_sec phy access
 *
 * @param vport_handle (input)
 *      vPort handle for the vPort where the packet matching rule must be added.
 *
 * @param rule_handle_p (output)
 *      Pointer to a memory location where where the rule handle will be stored.
 *
 * @param rule_p (input)
 *      Pointer to a memory location where the data for the rule is stored.
 *
 * This function is NOT re-entrant for the same rule of the same macsec_side.
 * This function is re-entrant for different macsec_side's or different rules
 * of the same macsec_side.
 *
 * This function cannot be called concurrently with bcm_plp_cfye_vport_remove() and
 * bcm_plp_cfye_rule_remove() functions for the same macsec_side.
 * This function can be called concurrently with any other CfyE API
 * function for the same or different macsec_side provided the API use order
 * is followed.
 *
 * If rule_p->key.num_tags is passed in as 0 then this function will
 * use a default value of 1 for rule_p->key.num_tags and rule_p->mask.num_tags.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_CFYE_INTERNAL_ERROR : failure
 */
bcm_plp_cfye_status_t bcm_plp_cfye_rule_add(char* chip_name, bcm_plp_sec_phy_access_t *pa,
                                            const bcm_plp_cfye_vport_handle_t vport_handle,
                                            bcm_plp_cfye_rule_handle_t *rule_handle_p,
                                            const bcm_plp_cfye_rule_t *rule_p);

/*! \brief bcm_plp_cfye_rule_remove
 *
 * Removes an already added rule from one classification device
 * instance identified by macsec_side parameter.
 *
 * API use order:
 *       A rule can be removed from a classification device instance only after
 *       this rule has been added to the device via the bcm_plp_cfye_rule_add()
 *       function.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param rule_handle (input)
 *      Rule handle for the rule to be removed.
 *
 * This function is NOT re-entrant for the same rule of the same macsec_side.
 * This function is re-entrant for different macsec_side's or different rules
 * of the same macsec_side.
 *
 * This function cannot be called concurrently with bcm_plp_cfye_vport_remove() and
 * bcm_plp_cfye_rule_add() functions for the same macsec_side.
 * This function can be called concurrently with any other CfyE API
 * function for the same or different macsec_side provided the API use order
 * is followed.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_CFYE_INTERNAL_ERROR : failure
 */
bcm_plp_cfye_status_t bcm_plp_cfye_rule_remove(char* chip_name, bcm_plp_sec_phy_access_t *pa,
                                               const bcm_plp_cfye_rule_handle_t rule_handle);

/*! \brief bcm_plp_cfye_rule_update
 *
 * Updates a packet matching rule for one classification device instance
 * identified by macsec_side parameter.
 *
 * Note: A rule must be updated to the same device (macsec_side) where
 *       the corresponding vPort was added via the bcm_plp_cfye_vport_add() function.
 *
 * API use order:
 *       A rule can be updated for a classification device instance only after
 *       the corresponding vPort has been added to this device
 *       via the bcm_plp_cfye_vport_add() function.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param rule_handle (input)
 *      Rule handle for rule to be enabled.
 *
 * @param rule_p (input)
 *      Pointer to a memory location where the data for the rule is stored.
 *
 * This function is NOT re-entrant for the same rule of the same macsec_side.
 * This function is re-entrant for different macsec_side's or different rules
 * of the same macsec_side.
 *
 * This function can be called concurrently with any other CfyE API
 * function for the same or different macsec_side provided the API use order
 * is followed.
 *
 * If rule_p->key.num_tags is passed in as 0 then this function will
 * use a default value of 1 for rule_p->key.num_tags and rule_p->mask.num_tags.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_CFYE_INTERNAL_ERROR : failure
 */
bcm_plp_cfye_status_t bcm_plp_cfye_rule_update(char* chip_name, bcm_plp_sec_phy_access_t *pa,
                                               const bcm_plp_cfye_rule_handle_t rule_handle,
                                               const bcm_plp_cfye_rule_t *rule_p);

/*! \brief bcm_plp_cfye_rule_enable
 *
 * Enables an already added rule for one classification device instance
 * identified by macsec_side parameter.
 *
 * API use order:
 *       A rule can be enabled after it has been added
 *       via the CfyE API bcm_plp_cfye_rule_add() function or updated via
 *       the bcm_plp_cfye_rule_updated() function for the same macsec_side.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param rule_handle (input)
 *      Rule handle for rule to be enabled.
 *
 * @param fsync (input)
 *      If true then this function will ensure that all the packets
 *      available in the device at the time of the function call are processed
 *      before the rule is enabled.
 *
 * This function is NOT re-entrant for the same Device when fsync is true.
 * This function is re-entrant for the same Device when fsync is false.
 * This function is re-entrant for different Devices.
 *
 * This function can be called concurrently with any other CfyE API function
 * for the same or different rule_handle of the same Device or
 * different Devices provided the API use order is followed.
 *
 * If fsync is set to true then this function cannot be called concurrently
 * with any other function of the CfyE API which also takes fsync parameter set
 * to true for the same Device.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_CFYE_INTERNAL_ERROR : failure
 */
bcm_plp_cfye_status_t bcm_plp_cfye_rule_enable(char* chip_name, bcm_plp_sec_phy_access_t *pa,
                                               const bcm_plp_cfye_rule_handle_t rule_handle,
                                               const unsigned char fsync);

/*! \brief bcm_plp_cfye_rule_disable
 *
 * Disables an already added rule for one classification device instance
 * identified by macsec_side parameter.
 *
 * API use order:
 *       A rule can be enabled after it has been added
 *       via the CfyE API bcm_plp_cfye_rule_add() function or updated via
 *       the bcm_plp_cfye_rule_update() function for the same macsec_side.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param rule_handle (input)
 *      Rule handle for rule to be enabled.
 *
 * @param fsync (input)
 *      If true then this function will ensure that all the packets
 *      available in the device at the time of the function call are processed
 *      before the rule is disabled.
 *
 * This function is NOT re-entrant for the same Device when fsync is true.
 * This function is re-entrant for the same Device when fsync is false.
 * This function is re-entrant for different Devices.
 *
 * This function can be called concurrently with any other CfyE API function
 * for the same or different rule_handle of the same Device or
 * different Devices provided the API use order is followed.
 *
 * If fsync is set to true then this function cannot be called concurrently
 * with any other function of the CfyE API which also takes fsync parameter set
 * to true for the same Device.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_CFYE_INTERNAL_ERROR : failure
 */
bcm_plp_cfye_status_t bcm_plp_cfye_rule_disable(char* chip_name, bcm_plp_sec_phy_access_t *pa,
                                                const bcm_plp_cfye_rule_handle_t rule_handle,
                                                const unsigned char fsync);

/*! \brief bcm_plp_cfye_rule_enable_disable
 *
 * Enables and/or disables an already added rule from one Classification device
 * instance identified by macsec_side parameter. Can also enable or disable all
 * rules for this device instance at once.
 *
 * API use order:
 *       An rule can be enabled or disabled after its transform record is
 *       installed via the SecY API bcm_plp_secy_sa_add() function and the rule is
 *       added via the bcm_plp_cfye_rule_add() function for the same macsec_side.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param rule_handle_disable (input)
 *      Rule handle for rule to be disabled. Will be ignored if equal to NULL.
 *
 * @param rule_handle_enable (input)
 *      Rule handle for rule to be enabled. Will be ignored if equal to NULL.
 *
 * @param enable_all (input)
 *      When set to true all rules will be enabled. Takes precedence over the
 *      other parameters.
 *
 * @param disable_all (input)
 *      When set to true all rules will be disabled. Takes precedence over the
 *      other parameters, except enable_all.
 *
 * @param fsync (input)
 *      If true then this function will ensure that all the packets
 *      available in the device at the time of the function call are processed
 *      before the rule is enabled or disabled or both.
 *
 * This function is NOT re-entrant for the same Device when fsync is true.
 * This function is re-entrant for the same Device when fsync is false.
 * This function is re-entrant for different Devices.
 *
 * This function can be called concurrently with any other CfyE API function
 * for the same or different rule_handles of the same Device or
 * different Devices provided the API use order is followed.
 *
 * If fsync is set to true then this function cannot be called concurrently
 * with any other function of the CfyE API which also takes fsync parameter set
 * to true for the same Device.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_CFYE_INTERNAL_ERROR : failure
 */
bcm_plp_cfye_status_t bcm_plp_cfye_rule_enable_disable(char* chip_name, bcm_plp_sec_phy_access_t *pa,
                                                      const bcm_plp_cfye_rule_handle_t rule_handle_disable,
                                                      const bcm_plp_cfye_rule_handle_t rule_handle_enable,
                                                      const unsigned char enable_all,
                                                      const unsigned char disable_all,
                                                      const unsigned char fsync);

/*! \brief bcm_plp_cfye_vport_id_get
 *
 * Gets vport id for one classification device instance
 *
 * API use order:
 *       A vPort can be added to a classification device instance only after this
 *       device has been initialized via the bcm_plp_cfye_device_init() and
 *       bcm_plp_cfye_vport_add() function.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * 
 * @param pa
 *      bcm_sec phy access
 *
 * @param vport_handle (input)
 *      vPort handle for the vPort where the packet matching rule must be added.
 *
 * @return
 *     Return vport id
 *
 */

unsigned int bcm_plp_cfye_vport_id_get(char* chip_name, bcm_plp_sec_phy_access_t *pa,
                                    const bcm_plp_cfye_vport_handle_t vport_handle);

/*! \brief bcm_plp_cfye_device_limits
 *
 * Returns the maximum number of channels, vPorts and/or rules of the
 * classification device instance identified by macsec_side parameter.
 *
 * API use order:
 *       This function can be called after the function bcm_plp_cfye_device_init() and
 *       before the function bcm_plp_cfye_device_uninit() is called.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param max_channel_count_p (output)
 *      Pointer to a memory location where the maximum number of Channels must
 *      be stored. Skipped if the pointer is NULL.
 *
 * @param maxv_port_count_p (output)
 *      Pointer to a memory location where the maximum number of vPorts must
 *      be stored. Skipped if the pointer is NULL.
 *
 * @param max_rule_count_p (output)
 *      Pointer to a memory location where the maximum number of TCAM rules
 *      must be stored. Skipped if the pointer is NULL.
 *
 * This function is re-entrant and may be called always as long as
 * the API use order is respected.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_CFYE_INTERNAL_ERROR : failure
 */

bcm_plp_cfye_status_t bcm_plp_cfye_device_limits(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                                 unsigned int *max_channel_count_p,
                                                 unsigned int *maxv_port_count_p,
                                                 unsigned int *max_rule_count_p);

/*! \brief bcm_plp_cfye_device_update
 *
 * This function updates the classification device control settings
 * for the specified channel.
 *
 * The BCM_PLP_CFYE_EVENT_STAT_TCAM_THR and BCM_PLP_CFYE_EVENT_STAT_CHAN_THR events can
 * be configured via the bcm_plp_cfye_device_t:stat_control_p data structure by
 * specifying the packet counter threshold to be reached in order for both
 * events to be generated by the CLassification Engine.
 * The bcm_plp_cfye_notify_request() can be used to request the asynchronous
 * notifications for these events to be signaled via
 * the bcm_plp_cfye_notify_function_t callback.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param control_p (input)
 *      Pointer to the memory location where the control parameters
 *      are stored, see bcm_plp_cfye_device_t.
 *
 * Return value
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_CFYE_INTERNAL_ERROR : failure
 */

bcm_plp_cfye_status_t bcm_plp_cfye_device_update(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                                 const bcm_plp_cfye_device_t *control_p);
/*! \brief bcm_plp_cfye_statistics_read
 *
 * This function reads the classification device statistics.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param stat_index (input)
 *      The statistics counter index (number) to read the statistics for.
 *
 * @param stat_p (output)
 *      Pointer to the memory location where the device statistics
 *      counter identified by stat_index will be stored.
 *
 * @param fsync (input)
 *      If true then this function will ensure that all the packets
 *      available in the device at the time of the function call are processed
 *      before the statistics is read.
 *
 * This function is NOT re-entrant for the same Device when fsync is true.
 * This function is re-entrant for the same Device when fsync is false.
 * This function is re-entrant for different Devices.
 *
 * If fsync is set to true then this function cannot be called concurrently
 * with any other function of the CfyE API which also takes fsync parameter set
 * to true for the same macsec_side.
 *
 * Return value
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_cfye_status_t bcm_plp_cfye_statistics_read(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                                   const unsigned int stat_index,
                                                   bcm_plp_cfye_statistics_t *stat_p,
                                                   const unsigned char fsync);

/*! \brief bcm_plp_cfye_statistics_summary_read
 *
 * Reads the values for one of TCAM counter summary registers.
 * These counters are only valid when BCM_PLP_CFYE_EVENT_STAT_TCAM_THR event is triggered.
 * Each bit tells if one corresponding TCAM rule has its statistics counter
 * crossed the configured threshold. When all the summary bits are cleared
 * the BCM_PLP_CFYE_EVENT_STAT_TCAM_THR event will also be cleared.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param start_offset (input)
 *      Start offset of the TCAM counter summary register to start reading from.
 *
 * @param summary_p (output)
 *      Pointer to a memory location where the content of the TCAM summary
 *      register s will be stored.
 *
 * @param count (input)
 *      Number of summary registers to read starting from the offset specified
 *      by the start_offset parameter.
 *
 * This function is NOT re-entrant for the same Device for overlapping set
 * of summary registers.
 * This function is re-entrant for the same Device for non-overlapping set
 * of summary registers.
 * This function is re-entrant for different Devices.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_cfye_status_t bcm_plp_cfye_statistics_summary_read(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                                           const unsigned int start_offset,
                                                           unsigned int *summary_p,
                                                           const unsigned int count);

/*! \brief bcm_plp_cfye_statistics_summary_channel_read
 *
 * Reads the values for one of TCAM counter summary registers. When all
 * the summary bits are cleared the BCM_PLP_CFYE_EVENT_STAT_CHAN_THR event will also
 * be cleared.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param ch_summary_p (output)
 *      Pointer to a memory location where the content of the channel counter
 *      summary will be stored.
 *
 * This function is NOT re-entrant for the same Device for overlapping set
 * of summary registers.
 * This function is re-entrant for the same Device for non-overlapping set
 * of summary registers.
 * This function is re-entrant for different Devices.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_cfye_status_t bcm_plp_cfye_statistics_summary_channel_read(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                                                   bcm_plp_cfye_statistics_channel_summary_t *ch_summary_p);

/*! \brief bcm_plp_cfye_vport_handle_issame
 *
 * Check whether provided Handle1 is equal to provided Handle2.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param handle1_p
 *      First handle
 *
 * @param handle2_p
 *      Second handle
 *
 * This function is re-entrant for the same or different macsec_side's.
 *
 * This function can be called concurrently with
 * any other CfyE or SecY API function for the same or different macsec_side.
 *
 * @return
 *    BCM_PLP_CFYE_STATUS_OK:  provided handles are equal\n
 *    BCM_PLP_CFYE_ERROR_BAD_PARAMETER: provided handles are not equal or incorrect input parameter
 */

bcm_plp_cfye_status_t bcm_plp_cfye_vport_handle_issame(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                      const bcm_plp_cfye_vport_handle_t handle1_p,
                                      const bcm_plp_cfye_vport_handle_t handle2_p);

/*! \brief bcm_plp_cfye_rule_handle_issame
 *
 * Check whether provided Handle1 is equal to provided Handle2.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param handle1_p
 *      First handle
 *
 * @param handle2_p
 *      Second handle
 *
 * This function is re-entrant for the same or different macsec_side's.
 *
 * This function can be called concurrently with any other CfyE API function
 * for the same or different macsec_side.
 *
 * @return
 *    BCM_PLP_CFYE_STATUS_OK:  provided handles are equal\n
 *    BCM_PLP_CFYE_ERROR_BAD_PARAMETER: provided handles are not equal or incorrect input parameter
 */

bcm_plp_cfye_status_t bcm_plp_cfye_rule_handle_issame(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                     const bcm_plp_cfye_rule_handle_t handle1_p,
                                     const bcm_plp_cfye_rule_handle_t handle2_p);

/*! \brief bcm_plp_cfye_intr_enable_set
 *
 * This API is used to enable CfyE interrupts for specified global an/or channel-specific interrupts
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param cfye_intr
 *      cfye interrupt structure to send interrupt event list
 *      NOTE: Supported interrupts are mentioned in CHIP specific documentation.
 *      $(CHIP_NAME)/bcm_plp_sec/bcm_plp_cfye_api.c : bcm_plp_<chip_name>_cfye_intr_enable_set
 *
 * This function is re-entrant for the same or different macsec_side's.
 *
 * This function can be called concurrently with any other CfyE API function
 * for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_cfye_status_t bcm_plp_cfye_intr_enable_set(char *chip_name, const bcm_plp_sec_phy_access_t *pa, const bcm_plp_cfye_intr_t *cfye_intr);

/*! \brief bcm_plp_cfye_intr_enable_get
 *
 * This API gets the enabled CfyE interrupts for specified global an/or channel-specific interrupts.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param cfye_intr
 *      cfye interrupt structure to get interrupt event list
 *      NOTE: Supported interrupts are mentioned in CHIP specific documentation.
 *      $(CHIP_NAME)/bcm_plp_sec/bcm_plp_cfye_api.c : bcm_plp_<chip_name>_cfye_intr_enable_get
 *
 * This function is re-entrant for the same or different macsec_side's.
 *
 * This function can be called concurrently with any other CfyE API function
 * for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_cfye_status_t bcm_plp_cfye_intr_enable_get(char *chip_name, const bcm_plp_sec_phy_access_t *pa, bcm_plp_cfye_intr_t *cfye_intr);

/*! \brief bcm_plp_cfye_intr_set
 *
 * This API is used to enable CfyE interrupts for specified global an/or channel-specific interrupts
 *
 * @param chip_name
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param cfye_intr
 *      cfye interrupt structure to send interrupt event list
 *      NOTE: Supported interrupts are mentioned in CHIP specific documentation.
 *      $(CHIP_NAME)/bcm_plp_sec/bcm_plp_cfye_api.c : bcm_plp_<chip_name>_cfye_intr_enable_set
 *
 * @param enable          Enable/Disable specified interrupt \n
 *                         1 - Enable specified interrupt \n
 *                         0 - Disable specified interrupt \n 
 *
 * This function is re-entrant for the same or different macsec_side's.
 *
 * This function can be called concurrently with any other CfyE API function
 * for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_cfye_status_t bcm_plp_cfye_intr_set(char *chip_name, const bcm_plp_sec_phy_access_t *pa, const bcm_plp_cfye_intr_t *cfye_intr, const unsigned int enable);

/*! \brief bcm_plp_cfye_intr_get
 *
 * This API gets the enabled CfyE interrupts for specified global an/or channel-specific interrupts.
 *
 * @param chip_name
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param cfye_intr
 *      cfye interrupt structure to get interrupt event list
 *      NOTE: Supported interrupts are mentioned in CHIP specific documentation.
 *      $(CHIP_NAME)/bcm_plp_sec/bcm_plp_cfye_api.c : bcm_plp_<chip_name>_cfye_intr_enable_get
 *
 * @param enable          Get Enabled status of specified interrupts in bitmapped form. Bitmapping varies based on the chip. \n
 *                        Refer to $(CHIP_NAME)/bcm_plp_sec/bcm_plp_cfye_api.c : bcm_plp_<chip_name>_cfye_intr_enable_get \n
 *                         '1' - interrupt is Enabled \n
 *                         '0' - interrupt is Disabled \n
 *
 * This function is re-entrant for the same or different macsec_side's.
 *
 * This function can be called concurrently with any other CfyE API function
 * for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_cfye_status_t bcm_plp_cfye_intr_get(char *chip_name, const bcm_plp_sec_phy_access_t *pa, bcm_plp_cfye_intr_t *cfye_intr, unsigned int *enable);

/*! \brief bcm_plp_cfye_intr_status_get
 *
 * This API gets the status of CfyE interrupts for specified global an/or channel-specific interrupts
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param cfye_intr_sts
 *      cfye interrupt structure to get interrupt event list
 *      NOTE: Supported interrupts are mentioned in CHIP specific documentation.
 *      $(CHIP_NAME)/bcm_plp_sec/bcm_plp_cfye_api.c : bcm_plp_<chip_name>_cfye_intr_status_get
 *
 * This function is re-entrant for the same or different macsec_side's.
 *
 * This function can be called concurrently with any other CfyE API function
 * for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_cfye_status_t bcm_plp_cfye_intr_status_get(char *chip_name, const bcm_plp_sec_phy_access_t *pa, bcm_plp_cfye_intr_t *cfye_intr_sts);


/*! \brief bcm_plp_cfye_intr_status_clear
 *
 * This API clears enabled interrupts status of CfyE interrupts for specified global an/or channel-specific interrupts
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param cfye_intr_clear
 *      cfye interrupt structure to send interrupt status clear event_mask list
 *      NOTE: Supported interrupts are mentioned in CHIP specific documentation.
 *      $(CHIP_NAME)/bcm_plp_sec/bcm_plp_cfye_api.c : bcm_plp_<chip_name>_cfye_intr_status_clear
 *
 * This function is re-entrant for the same or different macsec_side's.
 *
 * This function can be called concurrently with any other CfyE API function
 * for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_cfye_status_t bcm_plp_cfye_intr_status_clear(bcm_plp_sec_phy_access_t *pa, bcm_plp_cfye_intr_t *cfye_intr_clear);

/*! \brief bcm_plp_cfye_event_status_get
 *
 * This API gets the raw status of CfyE interrupts for specified global an/or channel-specific interrupts
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param cfye_event_sts
 *      cfye interrupt structure to get interrupt event_mask list
 *      NOTE: Supported interrupts are mentioned in CHIP specific documentation.
 *      $(CHIP_NAME)/bcm_plp_sec/bcm_plp_cfye_api.c : bcm_plp_<chip_name>_cfye_event_status_get
 *
 * This function is re-entrant for the same or different macsec_side's.
 *
 * This function can be called concurrently with any other CfyE API function
 * for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_cfye_status_t bcm_plp_cfye_event_status_get(bcm_plp_sec_phy_access_t *pa, bcm_plp_cfye_intr_t *cfye_event_sts);


/*! \brief  bcm_plp_cfye_rule_handle_get
 *
 * Gets the Rule handle from a Rule, using the Rule index
 *
 * @pre API use order:
 *      This function can be called after the function bcm_plp_cfye_device_init()
 *      and before the function bcm_plp_cfye_device_uninit() is called.
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param [in] rule_index
 *      Rule index for which the Rule handle must be returned.
 *
 * @param [out] rule_handle_p
 *     Pointer to a memory location where the Rule handle will be stored.
 *
 * This function is re-entrant for the same or different Devices.
 *
 * This function can be called concurrently with any other CfyE API
 * function for the same or different macsec_side provided the API use order
 * is followed.
 *
 * @return BCM_PLP_CFYE_STATUS_OK : success\n
 * @return BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter\n
 * @return BCM_PLP_CFYE_INTERNAL_ERROR : failure
 */

bcm_plp_cfye_status_t bcm_plp_cfye_rule_handle_get(bcm_plp_sec_phy_access_t *pa, const unsigned int rule_index, bcm_plp_cfye_rule_handle_t * const rule_handle_p);


/*! \brief bcm_plp_cfye_rule_index_get
 *
 * Gets the Rule index from a Rule, using the Rule handle.
 *
 * API use order:
 *      This function may be called for the rule_handle obtained via
 *      the cfyE_rule_add() function for the same macsec_side.
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param [in] rule_handle
 *      Rule handle of the Rule to get the index from.
 *
 * @param [out] rule_index_p
 *      Pointer to a memory location where the Rule index will be stored.
 *
 * This function is re-entrant for the same or different Devices.
 *
 * This function can be called concurrently with any other CfyE API
 * function for the same or different macsec_side provided the API use order
 * is followed.
 *
 * @return BCM_PLP_CFYE_STATUS_OK : success\n
 * @return BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_cfye_status_t bcm_plp_cfye_rule_index_get(bcm_plp_sec_phy_access_t *pa, const bcm_plp_cfye_rule_handle_t rule_handle, unsigned int * const rule_index_p);


/*! \brief bcm_plp_cfye_vport_handle_get
 *
 * Gets the vPort handle from an vPort, using the vPort index.
 *
 * @pre API use order:
 *      This function can be called after the function bcm_plp_cfye_device_init()
 *      and before the function bcm_plp_cfye_device_uninit() is called.
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param [in] vport_index
 *     vPort index for which the vPort handle must be returned.
 *
 * @param [out] vport_handle_p
 *     Pointer to a memory location where the vPort handle will be stored.
 *
 * This function is re-entrant for the same or different Devices.
 *
 * This function can be called concurrently with any other CfyE API
 * function for the same or different macsec_side provided the API use order
 * is followed.
 *
 * @return BCM_PLP_CFYE_STATUS_OK : success\n
 * @return BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter\n
 * @return BCM_PLP_CFYE_INTERNAL_ERROR : failure
 */
bcm_plp_cfye_status_t bcm_plp_cfye_vport_handle_get(bcm_plp_sec_phy_access_t *pa, const unsigned int vport_index, bcm_plp_cfye_vport_handle_t * const vport_handle_p);


/*! \brief bcm_plp_cfye_vport_index_get
 *
 * Gets the vPort index from an vPort, using the vPort handle.
 *
 * @pre API use order:
 *      This function may be called for the vport_handle obtained via
 *      the bcm_plp_cfye_vport_add() function for the same macsec_side.
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param [in] vport_handle
 *      vPort handle of the vPort to get the index from.
 *
 * @param [out] vport_index_p
 *      Pointer to a memory location where the vPort index will be stored.
 *
 * This function is re-entrant for the same or different Devices.
 *
 * This function can be called concurrently with any other CfyE API
 * function for the same or different macsec_side provided the API use order
 * is followed.
 *
 * @return BCM_PLP_CFYE_STATUS_OK : success\n
 * @return BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 */
bcm_plp_cfye_status_t bcm_plp_cfye_vport_index_get(bcm_plp_sec_phy_access_t *pa, const bcm_plp_cfye_vport_handle_t vport_handle, unsigned int * const vport_index_p);

/*! \brief bcm_plp_cfye_channel_vport_add
 *
 * Adds a new vPort (vPort policy) for one classification device instance
 * identified by macsec_side parameter and channel mode.
 *
 * Note: If a vPort is added for an SA then it must be added to the same SecY
 *       device (macsec_side) where the SA was added via the bcm_plp_secy_sa_add() function.
 *
 * API use order:
 *       A vPort can be added to a classification device instance only after this
 *       device has been initialized via the bcm_plp_cfye_device_init() function.
 *
 * @param pa1
 *      bcm_sec phy access
 *
 * @param vport_handle_p (output)
 *      Pointer to a memory location where where the vPort handle will be stored.
 *
 * @param vport_p (input)
 *      Pointer to a memory location where the data for the vPort is stored.
 *
 * @param channel_mode (input)
 *      Select the channel mode to create a vPort whether its MACsec or IPsec.
 *
 * This function is NOT re-entrant for the same vPort of the same macsec_side.
 * This function is re-entrant for different macsec_side's or different vPorts
 * of the same macsec_side.
 *
 * This function can be called concurrently with any other CfyE API
 * function for the same or different macsec_side provided the API use order
 * is followed.
 *
 * If vport_p->sectag_offset is passed in as 0 then this function will
 * use a default value of 12 for vport_p->sectag_offset.
 * i.e. whether vport_p->sectag_offset is set to 0 or 12, the default value of 12
 * is used internally.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_CFYE_INTERNAL_ERROR : failure
 *     BCM_PLP_CFYE_ERROR_DEVICE_RW : device read/write errors
 *
 */

bcm_plp_cfye_status_t bcm_plp_cfye_channel_vport_add(bcm_plp_sec_phy_access_t *pa1,
                                             bcm_plp_cfye_vport_handle_t *vport_handle_p,
                                             const bcm_plp_cfye_vport_t *vport_p,
                                             const bcm_plp_cfye_channel_mode_t channel_mode);

/*! \brief bcm_plp_cfye_device_limits_get
 *
 * Returns the maximum number of channels, vPorts and/or rules of the
 * classification device instance identified by macsec_side parameter.
 *
 * @pre  API use order:
 *       This function can be called after the function bcm_plp_cfye_device_init() and
 *       before the function bcm_plp_cfye_device_uninit() is called.
 *
 * @param pa1 (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *
 * @param [out] device_limits_p
 *      Pointer to a data structure where the device limits are returned.
 *
 * This function is re-entrant and may be called always as long as
 * the API use order is respected.
 *
 *
 * @return    BCM_PLP_CFYE_STATUS_OK : success
 * @return    BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 * @return    BCM_PLP_CFYE_INTERNAL_ERROR : failure
 */
bcm_plp_cfye_status_t bcm_plp_cfye_device_limits_get(bcm_plp_sec_phy_access_t *pa1, bcm_plp_cfye_device_limits_t* const device_limits_p);

/*! \brief bcm_plp_cfye_statistics_mtt_get
 *
 * This function reads the classification device statistics.
 *
 * @param pa1 (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *
 * @param [in] stat_index
 *      The statistics counter index (number) to read the statistics for.
 *
 * @param [out] stat_p
 *      Pointer to the memory location where the device statistics
 *      counter identified by stat_index will be stored.
 *
 * @param [in] fsync
 *      If true then this function will ensure that all the packets
 *      available in the device at the time of the function call are processed
 *      before the statistics is read.
 *
 * This function is NOT re-entrant for the same Device when fsync is true.\n
 * This function is re-entrant for the same Device when fsync is false.\n
 * This function is re-entrant for different Devices.
 *
 * If fsync is set to true then this function cannot be called concurrently
 * with any other function of the CfyE API which also takes fsync parameter set
 * to true for the same macsec_side.
 *
 * @return    BCM_PLP_CFYE_STATUS_OK : success
 * @return    BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 * @return other values: device read/write errors.
 */
bcm_plp_cfye_status_t bcm_plp_cfye_statistics_mtt_get(bcm_plp_sec_phy_access_t *pa1,
    const unsigned int stat_index, bcm_plp_cfye_mtt_stat_t* const stat_p, const unsigned char fsync);

/*! \brief bcm_plp_cfye_statistics_summary_mtt_read
 *
 * Reads the values for one of TCAM counter summary registers.
 * Each bit tells if one corresponding TCAM rule has its statistics counter
 * crossed the configured threshold. When all the summary bits are cleared
 * the BCM_PLP_CFYE_EVENT_STAT_TCAM_THR event will also be cleared.
 *
 * @param pa1 (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *
 * @param [out] summary_p
 *      Pointer to a memory location where the content of the TCAM summary
 *      registers will be stored.
 *
 * This function is NOT re-entrant for the same Device for overlapping set
 * of summary registers.\n
 * This function is re-entrant for the same Device for non-overlapping set
 * of summary registers.\n
 * This function is re-entrant for different Devices.
 *
 * @return    BCM_PLP_CFYE_STATUS_OK : success
 * @return    BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 * @return other values: device read/write errors.
 */
bcm_plp_cfye_status_t bcm_plp_cfye_statistics_summary_mtt_read(bcm_plp_sec_phy_access_t *pa1, unsigned int * const summary_p);

/*! \brief bcm_plp_cfye_rule_add_index
 *
 * Adds a new rule for matching a packet to a vPort identified by vport_handle
 * for one classification device instance identified by macsec_side parameter.
 * Using the given TCAM index.
 *
 * @note: If a rule is added for a vPort then it must be added to the same
 *       device (macsec_side) where the vPort was added via the bcm_plp_cfye_vport_add()
 *       function.
 * @note: The function bcm_plp_cfye_rule_add() allocates TCAM entries by itself and
 *       when this function is called, the given index may not be available.
 *       Either allocate all rules with bcm_plp_cfye_rule_add or allocate all rules
 *       with bcm_plp_cfye_rule_add_index()
 *
 * @pre API use order:
 *       A rule can be added to a classification device instance only after
 *       the vPort identified by vport_handle has been added to this device
 *       via the bcm_plp_cfye_vport_add() or bcm_plp_cfye_channel_vport_add function
 *
 * @param pa1 (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *
 * @param [in] vport_handle
 *      vPort handle for the vPort where the packet matching rule must be added.
 *
 * @param [out] rule_handle_p
 *      Pointer to a memory location where where the rule handle will be stored.
 *
 * @param [in] rule_p
 *      Pointer to a memory location where the data for the rule is stored.
 *
 * @param [in] rule_id
 *      TCAM index where the rule must be added. This entry must be free
 *      when the function is called.
 *
 * This function is NOT re-entrant for the same rule of the same macsec_side.
 * This function is re-entrant for different macsec_sides or different rules
 * of the same macsec_side.
 *
 * This function cannot be called concurrently with bcm_plp_cfye_vport_remove() and
 * bcm_plp_cfye_rule_remove() functions for the same macsec_side.
 * This function can be called concurrently with any other CfyE API
 * function for the same or different macsec_side provided the API use order
 * is followed.
 *
 * @note When this function returns an error other than BCM_PLP_CFYE_ERROR_BAD_PARAMETER
 *       and the returned Rule handle is not a null handle. an entry for
 *       this rule was allocated and it should be removed using
 *       bcm_plp_cfye_rule_remove().
 *
 * @return    BCM_PLP_CFYE_STATUS_OK : success
 * @return    BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 * @return    BCM_PLP_CFYE_INTERNAL_ERROR : failure
 * @return other values: device read/write errors.
 */
bcm_plp_cfye_status_t bcm_cfye_rule_add_index(bcm_plp_sec_phy_access_t *pa1,
    const bcm_plp_cfye_vport_handle_t vport_handle, bcm_plp_cfye_rule_handle_t *rule_handle_p,
    const bcm_plp_cfye_rule_t *rule_p, const unsigned int rule_id);

/*! \brief bcm_plp_cfye_mtt_update
 *
 * Updates an MTT entry for one classification device instance
 * identified by macsec_side parameter.
 *
 * @note A rule must be updated to the same device (macsec_side) where
 *       the corresponding vPort was added via the bcm_plp_cfye_channel_vport_add function.
 *
 * @pre  API use order:
 *       A rule can be updated for a classification device instance only after
 *       the corresponding vPort has been added to this device
 *       via the bcm_plp_cfye_channel_vport_add() function.
 *
 * @param pa1 (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *
 * @param [in] mtt_index
 *      Index of the MTT entry to be updated.
 *
 * @param [in] mtt_p
 *      Pointer to a memory location where the data for the rule is stored.
 *
 * This function is NOT re-entrant for the same rule of the same macsec_side.\n
 * This function is re-entrant for different macsec_sides or different rules
 * of the same macsec_side.
 *
 * This function can be called concurrently with any other CfyE API
 * function for the same or different macsec_side provided the API use order
 * is followed.
 *
 * @return    BCM_PLP_CFYE_STATUS_OK : success
 * @return    BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 * @return    BCM_PLP_CFYE_INTERNAL_ERROR : failure
 * @return other values: device read/write errors.
 */
bcm_plp_cfye_status_t bcm_plp_cfye_mtt_update(bcm_plp_sec_phy_access_t *pa1, const unsigned int mtt_index, const bcm_plp_cfye_mtt_t *const mtt_p);


/*! \brief bcm_plp_cfye_mtt_entry_enable_disable
 *
 * Enables or disables an MTT entry for one classification device instance
 * identified by macsec_side parameter.
 *
 * @note On devices with an external TCAM, rules cannot be enabled.
 *
 * @pre  API use order:
 *       A rule can be enabled after it has been added
 *       via the CfyE API bcm_plp_cfye_rule_add() function or updated via
 *       the bcm_plp_cfye_rule_update() function for the same macsec_side.
 *
 * @param pa1 (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *
 * @param [in] mtt_index
 *      MTT index to be enabled or disabled.
 *
 * @param fsync
 *      If true then this function will ensure that all the packets
 *      available in the device at the time of the function call are processed
 *      before the rule is enabled.
 *
 * @param fenable
 *      If true then enable MTT entry, false disable MTT entry.
 *
 * This function is NOT re-entrant for the same Device when fsync is true.\n
 * This function is re-entrant for the same Device when fsync is false.\n
 * This function is re-entrant for different Devices.
 *
 * This function can be called concurrently with any other CfyE API function
 * for the same or different rule_handle of the same Device or
 * different Devices provided the API use order is followed.
 *
 * If fsync is set to true then this function cannot be called concurrently
 * with any other function of the CfyE API which also takes fsync parameter set
 * to true for the same Device.
 *
 * @return    BCM_PLP_CFYE_STATUS_OK : success
 * @return    BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 * @return    BCM_PLP_CFYE_INTERNAL_ERROR : failure
 * @return other values: device read/write errors.
 */
bcm_plp_cfye_status_t bcm_plp_cfye_mtt_entry_enable_disable(bcm_plp_sec_phy_access_t *pa1, const unsigned int mtt_index, const unsigned char fsync, unsigned char fenable);


/*! \brief bcm_plp_cfye_mtt_enable_disable
 *
 * Enables and/or disables an MTT entry from one Classification device
 * instance identified by macsec_side parameter. Can also enable or disable all
 * rules for this device instance at once.
 *
 * @note On devices with an external TCAM, rules cannot be enabled.
 *
 * @param pa1 (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *
 * @param [in] mtt_enable
 *      MTT index of the entry to be enabled.
 *
 * @param [in] mtt_disable
 *      MTT index of the entry to be disabled.
 *
 * @param [in] enable_single
 *      Set if a single entry (indicated by mtt_enable) must be enabled
 *
 * @param [in] disable_single
 *      Set if a single entry (indicated by mtt_disable) must be disabled
 *
 * @param [in] enable_all
 *      When set to true all entries will be enabled. Takes precedence over the
 *      other parameters.
 *
 * @param [in] disable_all
 *      When set to true all entries will be disabled. Takes precedence over the
 *      other parameters, except enable_all.
 *
 * @param [in] fsync
 *      If true then this function will ensure that all the packets
 *      available in the device at the time of the function call are processed
 *      after the rule is enabled or disabled or both.
 *
 * This function is NOT re-entrant for the same Device when fsync is true.\n
 * This function is re-entrant for the same Device when fsync is false.\n
 * This function is re-entrant for different Devices.
 *
 * This function can be called concurrently with any other CfyE API function
 * for the same or different rule_handles of the same Device or
 * different Devices provided the API use order is followed.
 *
 * If fsync is set to true then this function cannot be called concurrently
 * with any other function of the CfyE API which also takes fsync parameter set
 * to true for the same Device.
 *
 * @return    BCM_PLP_CFYE_STATUS_OK : success
 * @return    BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 * @return    BCM_PLP_CFYE_INTERNAL_ERROR : failure
 * @return other values: device read/write errors.
 */
bcm_plp_cfye_status_t bcm_cfye_mtt_enable_disable(bcm_plp_sec_phy_access_t *pa1, const unsigned int mtt_enable, const unsigned int mtt_disable,
    const unsigned char enable_single, const unsigned char disable_single, const unsigned char enable_all, const unsigned char disable_all,
    const unsigned char fsync);

/*! \brief bcm_cfye_mtt_read
 *
 * Read the MTT matching rule at a given index,.
 *
 * @param pa1 (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *
 * @param [in] mtt_index
 *      MTT index of the MTT rule to be read.
 *
 * @param [out] mtt_p
 *      Pointer to a memory location where the data for the vPort is stored.
 *
 * @param [out] fenabled_p
 *      Indicate if the MTT entry is enabled.
 *
 * This function is re-entrant for the same or different Devices.
 *
 * This function can be called concurrently with any other CfyE API
 * function for the same or different macsec_side provided the API use order
 * is followed.
 * *
 * @return BCM_PLP_CFYE_STATUS_OK : success
 * @return BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 * @return BCM_PLP_CFYE_INTERNAL_ERROR : failure
 */
bcm_plp_cfye_status_t  bcm_cfye_mtt_read(bcm_plp_sec_phy_access_t *pa1, const unsigned int mtt_index, bcm_plp_cfye_mtt_t* const mtt_p, unsigned char * const fenabled_p);


/*! \brief bcm_plp_cfye_diag_mtt_dump
 *
 * Provide a diagnostics dump of all per-MTT configuration and status
 * information. This includes:
 * - The content of the rule (TCAM entry)
 * - flag to indicate whether rule is enabled.
 * - MTT statistics.
 *
 * @param pa1 (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *
 * @param [in] mtt_index
 *      Index of the MTT entry to be read.
 *
 * @param [in] fall_mtt
 *      Dump the information of all MTT entries instead of the one selected with
 *      MTTIndex.
 *
 * This function is NOT re-entrant for the same macsec_side.
 * This function is re-entrant for a different macsec_side.
 *
 * This function can be called concurrently with any CfyE API function
 * for a different device.
 *
 * @return BCM_PLP_CFYE_STATUS_OK : success
 * @return BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 * @return BCM_PLP_CFYE_INTERNAL_ERROR : failure
 */
bcm_plp_cfye_status_t bcm_plp_cfye_diag_mtt_dump(bcm_plp_sec_phy_access_t *pa1, const unsigned int mtt_index, const unsigned char fall_mtt);


/*! \brief bcm_plp_secy_device_init
 *
 * Initializes a SecY device instance identified by inteface id parameter.
 *
 * API use order:
 *       This function must be executed before any other of the bcm_plp_secy_*()
 *       or bcm_plp_cfye_*() functions may be called for this macsec_side.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_sec phy access
 *
 * @param settings_p (input)
 *      Pointer to a memory location where the device settings are stored.
 *
 * This function is NOT re-entrant for the same macsec_side.
 * This function is re-entrant for different macsec_side's.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */
bcm_plp_secy_status_t bcm_plp_secy_device_init(char* chip_name, bcm_plp_sec_phy_access_t *pa,
                         const bcm_plp_secy_settings_t * const settings_p);

/*! \brief bcm_plp_secy_device_uninit
 *
 * Uninitializes a SecY device instance identified by macsec_side parameter.
 *
 * API use order:
 *       This function must be called when the SecY device for this macsec_side
 *       is nolonger needed. After this function is called no other bcm_plp_cfye_*()
 *       or bcm_plp_secy_*() functions may be called for this macsec_side except the
 *       bcm_plp_secy_device_init() function.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_sec phy access
 *
 * This function is NOT re-entrant for the same macsec_side.
 * This function is re-entrant for different macsec_side's.
 *
 * This function cannot be called concurrently with any other CfyE or SecY
 * API function for the same macsec_side.
 * This function can be called concurrently with any other CfyE or SecY API
 * function for the different macsec_side.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 */
bcm_plp_secy_status_t bcm_plp_secy_device_uninit(char* chip_name, bcm_plp_sec_phy_access_t *pa);

/*! \brief bcm_plp_secy_sa_add
 *
 * Adds a new SA for a SecY device instance identified by macsec_side parameter.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_sec phy access
 *
 * @param vport (input)
 *      vport number to which the SA applies.
 *
 * @param sa_handle_p (output)
 *      Place holder where the SA handle will be stored that can be used
 *      in the bcm_plp_secy_sa*() function calls for this macsec_side.
 *
 * @param sa_p (input)
 *      Pointer to a memory location where the data for the new SA is stored.
 *
 * This function is NOT re-entrant for the same macsec_side.
 * This function is re-entrant for different macsec_side's.
 *
 * Note: This function cannot be called to add more than one SA on the same vport on egress direction.
 *   It is recommended to use bcm_plp_secy_sa_chain() to add more than one SA for the same vport in the egress direction.
 *   If bcm_plp_secy_sa_add() called to add another SA on same vport then it overwrites the current SA with new SA on egress direction.
 *   On Ingress direction bcm_plp_secy_sa_add can be called multiple times on the same vport.
 *
 * This function cannot be called concurrently with the bcm_plp_secy_sa_remove()
 * function for the same macsec_side.
 * This function can be called concurrently with any other CfyE or SecY API
 * function for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */
bcm_plp_secy_status_t bcm_plp_secy_sa_add(char* chip_name, bcm_plp_sec_phy_access_t *pa,
                                          const unsigned int vport,
                                          bcm_plp_secy_sa_handle_t * const sa_handle_p,
                                          const bcm_plp_secy_sa_t * const sa_p);

/*! \brief bcm_plp_secy_sa_update
 *
 * Updates SA flow parameters for an already added SA for a SecY device
 * instance identified by macsec_side parameter.
 *
 * Note: This function does not update the SA transform record data and it
 *       cannot be used to update the key in the transform record.
 *
 * API use order:
 *      This function may be called for the sa_handle obtained via
 *      the bcm_plp_secy_sa_add() function for the same macsec_side.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_sec phy access
 *
 * @param sa_handle (input)
 *      SA handle of the SA to be updated.
 *
 * @param sa_p (input)
 *      Pointer to a memory location where the new parameters for the SA are
 *      stored.
 *
 * This function is re-entrant for the same of different macsec_side's.
 *
 * This function cannot be called concurrently with the bcm_plp_secy_sa_remove()
 * function for the same macsec_side.
 * This function can be called concurrently with any other CfyE or SecY API
 * function for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */
bcm_plp_secy_status_t bcm_plp_secy_sa_update(char* chip_name, bcm_plp_sec_phy_access_t *pa,
                                             const bcm_plp_secy_sa_handle_t sa_handle,
                                             const bcm_plp_secy_sa_t * const sa_p);

/*! \brief bcm_plp_secy_sa_read
 *
 * Reads (a part of) a transform record of an already added SA from a SecY
 * device instance identified by macsec_side parameter.
 *
 * API use order:
 *      This function may be called for the sa_handle obtained via the
 *      bcm_plp_secy_sa_add() function for the same macsec_side.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_sec phy access
 *
 * @param sa_handle (input)
 *      SA handle of the SA to be read.
 *
 * @param word_offset (input)
 *      Word offset in transform record where the data should be read from.
 *
 * @param word_count (input)
 *      Number of words which must be read from the SA transform record.
 *
 * @param transform_p (output)
 *      Pointer to the memory location where the word_count 32-bit words
 *      of the SA transform record will be stored.
 *
 * This function is re-entrant.
 *
 * This function can be called concurrently with any other CfyE or SecY API
 * function for the same or different sa_handle of the same or different
 * macsec_side provided the user order of the API is followed.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */
bcm_plp_secy_status_t bcm_plp_secy_sa_read(char* chip_name, bcm_plp_sec_phy_access_t *pa,
                                           const bcm_plp_secy_sa_handle_t sa_handle,
                                           const unsigned int word_offset,
                                           const unsigned int word_count,
                                           unsigned int * transform_p);

/*! \brief bcm_plp_secy_sa_remove
 *
 * Removes a previously added SA from a SecY device instance identified by
 * macsec_side parameter.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_sec phy access
 *
 * @param sa_handle (input)
 *      SA handle of the SA to be removed. After this function returns this
 *      handle should not be used anymore with the bcm_plp_secy_sa*() functions.
 *
 * This function is NOT re-entrant for the same macsec_side.
 * This function is re-entrant for different macsec_side's.
 *
 * Note: This function can be called only when SA added using bcm_plp_secy_sa_chain() on the same vport on egress direction.
 *
 * This function cannot be called concurrently with the bcm_plp_secy_sa_add()
 * function for the same macsec_side.
 * This function cannot be called concurrently with the bcm_plp_secy_sa_read()
 * function for the same sa_handle.
 * This function can be called concurrently with any other CfyE or SecY API
 * function for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */
bcm_plp_secy_status_t bcm_plp_secy_sa_remove(char* chip_name, bcm_plp_sec_phy_access_t *pa,
                                             const bcm_plp_secy_sa_handle_t sa_handle);

/*! \brief bcm_plp_secy_rules_sectag_update
 *
 * Updates rules for SecTag parsing for port.
 *
 * API use order:
 *       Rules can be updated for a SecY device instance only after
 *       this device has been initialized via the bcm_plp_secy_device_init()
 *       function.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_sec phy access
 *
 * @param sec_tag_rules_p (input)
 *     Pointer to a memory location where the SecTAG parsing and compare rules
 *     for each packet are specified.
 *
 * This function is re-entrant for the same or different Devices.
 *
 * This function can be called concurrently with any other CfyE or SecY API
 * function for the same or different macsec_side provided the API use order
 * is followed.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 */
bcm_plp_secy_status_t bcm_plp_secy_rules_sectag_update(char* chip_name, bcm_plp_sec_phy_access_t *pa,
                                 const bcm_plp_secy_rule_sectag_t * const sec_tag_rules_p);

/*! \brief bcm_plp_secy_bypass_get
 *
 * Reads the current port low-latency bypass setting.
 *
 * API use order:
 *       This function can be called for a SecY device only after this
 *       device has been initialized via the bcm_plp_secy_device_init() function.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_sec phy access
 *
 * @param fbypass (output)
 *      Pointer to a unsigned char indication in which the setting must be returned
 *      true if channel is set to low-latency bypass, false if channel is
 *      set for normal operation.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 */
bcm_plp_secy_status_t bcm_plp_secy_bypass_get(char* chip_name, bcm_plp_sec_phy_access_t *pa,
                                unsigned char * const fbypass);

/*! \brief bcm_plp_secy_bypass_set
 *
 * Configures port for low-latency bypass.
 *
 * API use order:
 *       This function can be called for a SecY device only after this
 *       device has been initialized via the bcm_plp_secy_device_init() function.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_sec phy access
 *
 * @param fbypass (input)
 *      true if channel is set to low-latency bypass, false if channel is
 *      set for normal operation.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 */
bcm_plp_secy_status_t bcm_plp_secy_bypass_set(char* chip_name, bcm_plp_sec_phy_access_t *pa,
                                const unsigned char fbypass);

/*! \brief bcm_plp_secy_config_set
 *
 * Sets the port configuration of the device.
 *
 * API use order:
 *       This function can be called for a SecY device only after this
 *       device has been initialized via the bcm_plp_secy_device_init() function.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 * @param pa
 *      bcm_sec phy access
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 */
bcm_plp_secy_status_t bcm_plp_secy_config_set(char* chip_name, bcm_plp_sec_phy_access_t *pa);


/*! \brief bcm_plp_secy_channel_config_set
 *
 * Set the channel configuration of the device.
 *
 * API use order:
 *       This function can be called for a SecY device only after this
 *       device has been initialized via the bcm_plp_secy_device_init() function.
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param channel_config_p (input)
 *     Pointer to a memory location where the configuration parameters describing the channel
 *     are specified.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 */
bcm_plp_secy_status_t bcm_plp_secy_channel_config_set(bcm_plp_sec_phy_access_t *pa, bcm_plp_secy_channel_params_t *channel_config_p);


/*! \brief bcm_secy_channel_config_get
 *
 * Read the channel configuration mode of the device.
 *
 * API use order:
 *       This function can be called for a SecY device only after this
 *       device has been initialized via the bcm_secy_device_init() function.
 *
 * @param pa1
 *      bcm_sec phy access
 *
 * @param channel_p (output)
 *     Pointer to a memory location where the configuration must be stored.
 *
 * This function is re-entrant for the same or different Devices.
 * This function cannot be called concurrently with bcm_secy_channel_config_set for the same macsec_side.
 * It can be called concurrently with other functions for the same macsec_side or any function for a different macsec_side.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_secy_status_t
bcm_secy_channel_config_get(bcm_plp_sec_phy_access_t *pa1, bcm_plp_secy_channel_t *channel_p);


/*! \brief bcm_plp_secy_device_limits
 *
 * Returns the maximum number of channels, vports, Security Associations (SAs)
 * and/or Secure CHannels (SCs) of the SecY device instance identified by
 * macsec_side parameter.
 *
 * API use order:
 *       This function can be called after the function bcm_plp_secy_device_init() and
 *       before the function bcm_plp_secy_device_uninit() is called.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param max_channel_count_p (output)
 *      Pointer to a memory location where the maximum number of Channels must
 *      be stored. Skipped if the pointer is NULL.
 *
 * @param maxv_port_count_p (output)
 *      Pointer to a memory location where the maximum number of vports must
 *      be stored. Skipped if the pointer is NULL.
 *
 * @param max_sa_count_p (output)
 *      Pointer to a memory location where the maximum number of SAs must be
 *      stored. Skipped if the pointer is NULL.
 *
 * @param max_sc_count_p (output)
 *      Pointer to a memory location where the maximum number of SCs must be
 *      stored. Skipped if the pointer is NULL.
 *
 * This function is re-entrant and called always as long as the API use order
 * is respected.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_device_limits(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                           unsigned int *max_channel_count_p,
                           unsigned int *maxv_port_count_p,
                           unsigned int *max_sa_count_p,
                           unsigned int *max_sc_count_p);

/*! \brief bcm_plp_secy_device_count_summary_psecy_checkandclear
 *
 * Reads the values for the Per-SecY count summary registers and clear the
 * bits that are set by hardware. Each bit represents a SecY that has a
 * statistics counter that crossed the threshold.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param secy_indexes_pp (output)
 *      Pointer to a memory location where a set of SecY indexes that have
 *      their statistics crossed the threshold will be stored.
 *
 * @param num_secy_indexes_p (output)
 *      Pointer to a memory location where to save number of SecY indexes
 *      whose statistics counters crossed the threshold.
 *
 * This function is NOT re-entrant for the same Device.
 * This function is re-entrant for different Devices.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_device_count_summary_psecy_checkandclear(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                                             unsigned int **secy_indexes_pp,
                                                             unsigned int *num_secy_indexes_p);

/*! \brief bcm_plp_secy_device_count_summary_secy_checkandclear
 *
 * Reads the value of a SecY counter summary register and clear the bits that
 * are set by hardware. Each bit represents a SecY statistics counter. If the
 * bit is set it indicates that the corresponding counter has crossed the set
 * threshold.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param secy_index (input)
 *      SecY index of the SecY to be checked.
 *
 * @param count_summary_secy_p (output)
 *      Pointer to a memory location in which a set of bits is returned,
 *      each bit represents a SecY statistics counter.
 *
 * This function is NOT re-entrant for the same Device.
 * This function is re-entrant for different Devices.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_device_count_summary_secy_checkandclear(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                                            const unsigned int secy_index,
                                                            unsigned int *count_summary_secy_p);

/*! \brief bcm_plp_secy_device_count_summary_pifc_checkandclear
 *
 * Reads the values for Per-IFC count summary registers and clear the bits
 * that are set by hardware. Each bit represents an IFC (interface) that has
 * a statistics counter that crossed the threshold.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param ifc_indexes_pp (output)
 *      Pointer to a memory location where a set of IFC indexes that have
 *      their statistics crossed the threshold will be stored.
 *
 * @param num_ifc_indexes_p (output)
 *      Pointer to a memory location where to save number of IFC indexes
 *      whose statistics counters crossed the threshold.
 *
 * This function is NOT re-entrant for the same Device.
 * This function is re-entrant for different Devices.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_device_count_summary_pifc_checkandclear(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                                    unsigned int **ifc_indexes_pp,
                                                    unsigned int *num_ifc_indexes_p);

/*! \brief bcm_plp_secy_device_count_summary_ifc_checkandclear
 *
 * Reads the value of a IFC counter summary register and clear the bits that
 * are set by hardware. Each bit represents an IFC statistics counter. If the
 * bit is set it indicates that the corresponding counter has crossed the set
 * threshold.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param ifc_index (input)
 *      IFC index of the IFC to be checked.
 *
 * @param count_summary_ifc_p (output)
 *      Pointer to a memory location in which a set of bits is returned,
 *      each bit represents one IFC statistics counter.
 *
 * This function is NOT re-entrant for the same Device.
 * This function is re-entrant for different Devices.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_device_count_summary_ifc_checkandclear(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                                   const unsigned int ifc_index,
                                                   unsigned int *count_summary_ifc_p);

/*! \brief bcm_plp_secy_device_count_summary_pifc1_checkandclear
 *
 * Reads the values for Per-IFC1 count summary registers and clear the bits
 * that are set by hardware. Each bit represents an IFC1 (interface1) that has
 * a statistics counter that crossed the threshold.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param ifc_indexes_pp (output)
 *      Pointer to a memory location where a set of IFC1 indexes that have
 *      their statistics crossed the threshold will be stored.
 *
 * @param num_ifc_indexes_p (output)
 *      Pointer to a memory location where to save number of IFC1 indexes
 *      whose statistics counters crossed the threshold.
 *
 * This function is NOT re-entrant for the same Device.
 * This function is re-entrant for different Devices.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_device_count_summary_pifc1_checkandclear(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                                     unsigned int **ifc_indexes_pp,
                                                     unsigned int *num_ifc_indexes_p);

/*! \brief bcm_plp_secy_device_count_summary_ifc1_checkandclear
 *
 * Reads the value of a IFC1 counter summary register and clear the bits that
 * are set by hardware. Each bit represents an IFC1 statistics counter. If the
 * bit is set it indicates that the corresponding counter has crossed the set
 * threshold.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param ifc_index (input)
 *      IFC1 index of the IFC1 to be checked.
 *
 * @param count_summary_ifc_p (output)
 *      Pointer to a memory location in which a set of bits is returned,
 *      each bit represents one IFC1 statistics counter.
 *
 * This function is NOT re-entrant for the same Device.
 * This function is re-entrant for different Devices.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_device_count_summary_ifc1_checkandclear(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                                    const unsigned int ifc_index,
                                                    unsigned int *count_summary_ifc_p);

/*! \brief bcm_plp_secy_device_count_summary_prxcam_checkandclear
 *
 * Reads the values for Per-RxCAM count summary registers and clear the bits
 * that are set by hardware. Each bit represents an RxCAM hit counter that has
 * crossed the threshold.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param rxcam_indexes_pp (output)
 *      Pointer to a memory location where a set of RxCAM hit counter indexes
 *      that have their statistics crossed the threshold will be stored.
 *
 * @param num_rxcam_indexes_p (output)
 *      Pointer to a memory location where to save number of RxCAM hit counter
 *      indexes whose statistics counters crossed the threshold.
 *
 * This function is NOT re-entrant for the same Device.
 * This function is re-entrant for different Devices.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_device_count_summary_prxcam_checkandclear(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                                      unsigned int **rxcam_indexes_pp,
                                                      unsigned int *num_rxcam_indexes_p);

/*! \brief bcm_plp_secy_device_count_summary_psa_checkandclear
 *
 * Reads the values for Per-SA expired summary registers and clear the bits
 * that are set by hardware. Each bit represents a SA that has a statistics
 * counter that crossed the threshold.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param sa_indexes_pp (output)
 *      Pointer to a memory location where a set of SA indexes that have
 *      their statistics crossed the threshold will be stored.
 *
 * @param num_sa_indexes_p (output)
 *      Pointer to a memory location where to save number of SA indexes whose
 *      statistics counters crossed the threshold.
 *
 * This function is NOT re-entrant for the same Device.
 * This function is re-entrant for different Devices.
 *
 * This function cannot be called concurrently with bcm_plp_secy_sa_remove
 * for the same macsec_side.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_device_count_summary_psa_checkandclear(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                                   unsigned int **sa_indexes_pp,
                                                   unsigned int *num_sa_indexes_p);

/*! \brief bcm_plp_secy_device_count_summary_sa_checkandclear
 *
 * Reads the value of a SA statistics summary register and clear the bits that
 * are set by hardware. Each bit represents a SA statistics counter. If the
 * bit is set it indicates that the corresponding counter has crossed the set
 * threshold.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param sa_index (input)
 *      SA index for the SA to be checked.
 *
 * @param count_summary_sa_p (output)
 *      Pointer to a memory location where saves a set of bits, each of them
 *      represents one SA statistics counters.
 *
 * This function is NOT re-entrant for the same Device.
 * This function is re-entrant for different Devices.
 *
 * This function cannot be called concurrently with bcm_plp_secy_sa_remove
 * for the same macsec_side.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_device_count_summary_sa_checkandclear(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                                  const unsigned int sa_index,
                                                  unsigned int *count_summary_sa_p);

/*! \brief bcm_plp_secy_device_count_summary_channel_checkandclear
 *
 * Reads the value of the channel statistics summary register and clear the
 * bits that are set by hardware. The statistics counters of all channels are
 * reflected in these bits in groups of four bits, starting with channel 0 at
 * bit 0.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param channel_summary_pp (input/output)
 *      Pointer to a memory location where a set of channel summaries, each
 *      entry represents a channel that has one of its statistics counters
 *      incremented.
 *      The summary entry layout is as follows:
 *      [ 0..15] - The channel number
 *      [16..19] - The incremented statistics counters indications
 *
 * @param num_channel_summaries_p (output)
 *      Pointer to a memory location where to save number of channel whose
 *      statistics counters are incremented.
 *
 * This function is NOT re-entrant for the same Device.
 * This function is re-entrant for different Devices.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_device_count_summary_channel_checkandclear(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                                       unsigned int **channel_summary_pp,
                                                       unsigned int *num_channel_summaries_p);

/*! \brief bcm_plp_secy_sa_handle_issame
 *
 * Checks whether the provided Handle1 is equal to provided Handle2.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param handle1_p
 *      First handle
 *
 * @param handle2_p
 *      Second handle
 *
 * This function is re-entrant for the same or different macsec_side's.
 *
 * This function can be called concurrently with any other CfyE or SecY API
 * function for the same or different macsec_side.
 *
 * @return
 *    BCM_PLP_SECY_STATUS_OK:  provided handles are equal\n
 *    BCM_PLP_SECY_ERROR_BAD_PARAMETER: provided handles are not equal or incorrect input parameter
 */

bcm_plp_secy_status_t bcm_plp_secy_sa_handle_issame(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                   const bcm_plp_secy_sa_handle_t *handle1_p,
                                   const bcm_plp_secy_sa_handle_t *handle2_p);

/*! \brief bcm_plp_secy_sa_handle_sa_index_issame
 *
 * Checks whether the provided Handle points to the same SA as the provided
 * SA index.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param sa_handle
 *      SA handle
 *
 * @param sa_index
 *      SA index
 *
 * This function is re-entrant for the same or different macsec_side's.
 *
 * This function can be called concurrently with any other CfyE or SecY API
 * function for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK:  the provided handle points the same SA as the provided index\n
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER: the provided handle points to different SA as the provided index or incorrect input parameter
 */

bcm_plp_secy_status_t bcm_plp_secy_sa_handle_sa_index_issame(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                           const bcm_plp_secy_sa_handle_t sa_handle,
                                           const unsigned int sa_index);

/*! \brief bcm_plp_secy_sa_crypt_auth_bypass_len_update
 *
 * Updates the length of the bypass data during crypt-authenticate operation
 * for a SecY device identified by macsec_side. The bypass data should contain
 * MAC header to be able to classify the packet into the corresponding
 * crypto-authenticate flow control register and additionally it might include
 * the IV used in the transformation.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param bypass_length (input)
 *      The length in bytes_of the bypass data.
 *      This size must not exceed 63 bytes. The recommended value is 14+16, which
 *      corresponds to MAC header + 16 bytes for external IV.
 *
 * This function is re-entrant for the same or different macsec_side's.
 *
 * This function can be called concurrently with any other function for the
 * same or different macsec_side's.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_secy_status_t
bcm_plp_secy_crypt_auth_bypass_len_update(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                        const unsigned int bypass_length);

/*! \brief bcm_plp_secy_sa_nextpn_update
 *
 * Updates the NextPN field for an inbound SA.
 *
 * API use order:
 *      This function may be called for the sa_handle obtained via the
 *      bcm_plp_secy_sa_add() function for the same macsec_side.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param sa_handle (input)
 *      SA handle of the SA to be updated.
 *
 * @param next_pn_lo (input)
 *      Least significant 32 bits of new NextPN. For 32-bit sequence numbers
 *      this is the entire sequence number.
 *
 * @param next_pn_hi (input)
 *      Most significant 32 bits of new NextPN. Only applicable for 64-bit
 *      sequence numbers, will be ignored for 32-bit sequence numbers.
 *
 * @param fnext_pn_written_p (output)
 *      flag to indicate that NextPN is actually written. Output not provided
 *      if pointer is NULL.
 *
 * This function is NOT re-entrant for the same macsec_side.
 * This function is re-entrant for different macsec_side's.
 *
 * This function cannot be called concurrently with the bcm_plp_secy_sa_remove()
 * function for the same macsec_side.
 * This function can be called concurrently with any other CfyE or SecY API
 * function for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_sa_nextpn_update(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                              const bcm_plp_secy_sa_handle_t sa_handle,
                              const unsigned int next_pn_lo,
                              const unsigned int next_pn_hi,
                              unsigned char *fnext_pn_written_p);

/*! \brief bcm_plp_secy_sa_chain
 *
 * Adds a new SA transform record and chain it to the current active SA.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param active_sa_handle (input)
 *      SA handle of the current active SA.
 *
 * @param new_sa_handle_p (output)
 *      Place holder where the SA handle will be stored that can be used
 *      in the bcm_plp_secy_sa*() function calls for this macsec_side.
 *
 * @param new_sa_p (input)
 *      Pointer to a memory location where the data for the new SA is stored.
 *
 * This function is NOT re-entrant for the same macsec_side.
 * This function is re-entrant for different macsec_side's.
 *
 * This function cannot be called concurrently with the bcm_plp_secy_sa_add() and
 * bcm_plp_secy_sa_remove() function for the same macsec_side.
 * This function can be called concurrently with any other CfyE or SecY API
 * function for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_sa_chain(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                      const bcm_plp_secy_sa_handle_t active_sa_handle,
                      bcm_plp_secy_sa_handle_t *new_sa_handle_p,
                      const bcm_plp_secy_sa_t *new_sa_p);

/*! \brief bcm_plp_secy_sa_switch
 *
 * Manually switchs to the new SA from the current active SA.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param active_sa_handle (input)
 *      SA handle of the current active SA.
 *
 * @param new_sa_handle (input)
 *      SA handle of the SA to be switched to.
 *
 * @param new_sa_p (input)
 *      Pointer to a memory location where the data for the new SA is stored.
 *
 * This function is NOT re-entrant for the same macsec_side.
 * This function is re-entrant for different macsec_side's.
 *
 * Note: This function can be called only when SA is added using bcm_plp_secy_sa_chain() on the same vport.
 *       bcm_plp_secy_sa_switch should be called only for SAs added using bcm_sey_sa_chain().
 *
 * This function cannot be called concurrently with the bcm_plp_secy_sa_remove()
 * function for the same macsec_side.
 * This function can be called concurrently with any other CfyE or SecY API
 * function for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_sa_switch(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                       const bcm_plp_secy_sa_handle_t active_sa_handle,
                       const bcm_plp_secy_sa_handle_t new_sa_handle,
                       const bcm_plp_secy_sa_t *new_sa_p);

/*! \brief bcm_plp_secy_sa_statistics_e_get
 *
 * Reads egress SA statistics from a SecY device instance identified by
 * macsec_side parameter.
 *
 * Note: This function can be called for the device that has been initialized
 *       for the egress or combined egress/ingress role.
 *
 * API use order:
 *      This function may be called for the sa_handle obtained via
 *      the bcm_plp_secy_sa_add() function for the same macsec_side.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param sa_handle (input)
 *      SA handle of the SA for which the statistics must be read.
 *
 * @param stat_p (output)
 *      Pointer to a memory location where the egress SA statistics
 *      will be stored.
 *
 * @param fsync (input)
 *      If true then this function will ensure that all the packets
 *      available in the device at the time of the function call are processed
 *      before the statistics is read.
 *
 * This function is NOT re-entrant for the same sa_handle no matter what fsync
 * value is.
 * This function is NOT re-entrant for the same Device when fsync is true.
 * This function is re-entrant for the same Device when fsync is false.
 * This function is re-entrant for different Devices.
 *
 * If fsync is set to true then this function cannot be called concurrently
 * with any other function of the SecY API which also takes fsync parameter set
 * to true for the same macsec_side.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_sa_statistics_e_get(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                 const bcm_plp_secy_sa_handle_t sa_handle,
                                 bcm_plp_secy_sa_stat_e_t *stat_p,
                                 const unsigned char fsync);

/*! \brief bcm_plp_secy_sa_statistics_i_get
 *
 * Reads ingress SA statistics from a SecY device instance identified by
 * macsec_side parameter.
 *
 * Note: This function can be called for the device that has been initialized
 *       for the ingress or combined egress/ingress role.
 *
 * API use order:
 *      This function may be called for the sa_handle obtained via
 *      the bcm_plp_secy_sa_add() function for the same macsec_side.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param sa_handle (input)
 *      SA handle of the SA for which the statistics must be read.
 *
 * @param stats_p (output)
 *      Pointer to a memory location where the ingress SA statistics
 *      will be stored.
 *
 * @param fsync (input)
 *      If true then this function will ensure that all the packets
 *      available in the device at the time of the function call are processed
 *      before the statistics is read.
 *
 * This function is NOT re-entrant for the same sa_handle no matter what fsync
 * value is.
 * This function is NOT re-entrant for the same Device when fsync is true.
 * This function is re-entrant for the same Device when fsync is false.
 * This function is re-entrant for different Devices.
 *
 * If fsync is set to true then this function cannot be called concurrently
 * with any other function of the SecY API which also takes fsync parameter set
 * to true for the same macsec_side.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_sa_statistics_i_get(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                 const bcm_plp_secy_sa_handle_t sa_handle,
                                 bcm_plp_secy_sa_stat_i_t *stats_p,
                                 const unsigned char fsync);

/*! \brief bcm_plp_secy_secy_statistics_e_get
 *
 * Reads egress SecY statistics from a SecY device instance identified by
 * macsec_side parameter.
 *
 * Note: This function can be called for the device that has been initialized
 *       for the egress or combined egress/ingress role.
 *
 * API use order:
 *      This function may be called for the sa_handle obtained via
 *      the bcm_plp_secy_sa_add() function for the same macsec_side.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param vport (input)
 *      vport for which the SecY statistics must be read.
 *
 * @param stats_p (output)
 *      Pointer to a memory location where the egress SecY statistics
 *      will be stored.
 *
 * @param fsync (input)
 *      If true then this function will ensure that all the packets
 *      available in the device at the time of the function call are processed
 *      before the statistics is read.
 *
 * This function is NOT re-entrant for the same vport no matter what fsync
 * value is.
 * This function is NOT re-entrant for the same Device when fsync is true.
 * This function is re-entrant for the same Device when fsync is false.
 * This function is re-entrant for different Devices.
 *
 * If fsync is set to true then this function cannot be called concurrently
 * with any other function of the SecY API which also takes fsync parameter set
 * to true for the same Device.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_secy_statistics_e_get(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                              const unsigned int vport,
                              bcm_plp_secy_secy_stat_e_t *stats_p,
                              const unsigned char fsync);

/*! \brief bcm_plp_secy_secy_statistics_i_get
 *
 * Reads ingress SecY statistics from a SecY device instance identified by
 * macsec_side parameter.
 *
 * Note: This function can be called for the device that has been initialized
 *       for the ingress or combined egress/ingress role.
 *
 * API use order:
 *      This function may be called for the sa_handle obtained via
 *      the bcm_plp_secy_sa_add() function for the same macsec_side.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param vport (input)
 *      vport for which the SecY statistics must be read.
 *
 * @param stats_p (output)
 *      Pointer to a memory location where the ingress SecY statistics
 *      will be stored.
 *
 * @param fsync (input)
 *      If true then this function will ensure that all the packets
 *      available in the device at the time of the function call are processed
 *      before the statistics is read.
 *
 * This function is NOT re-entrant for the same vport no matter what fsync
 * value is.
 * This function is NOT re-entrant for the same Device when fsync is true.
 * This function is re-entrant for the same Device when fsync is false.
 * This function is re-entrant for different Devices.
 *
 * If fsync is set to true then this function cannot be called concurrently
 * with any other function of the SecY API which also takes fsync parameter set
 * to true for the same Device.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_secy_statistics_i_get(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                              unsigned int vport,
                              bcm_plp_secy_secy_stat_i_t *stats_p,
                              const unsigned char fsync);

/*! \brief bcm_plp_secy_ifc_statistics_e_get
 *
 * Reads egress interface statistics from a SecY device instance identified
 * by macsec_side parameter.
 *
 * Note: This function can be called for the device that has been initialized
 *       for the egress or combined egress/ingress role.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param vport (input)
 *      vport for which the interface statistics must be read.
 *
 * @param stat_p (output)
 *      Pointer to a memory location where the egress interface statistics
 *      will be stored.
 *
 * @param fsync (input)
 *      If true then this function will ensure that all the packets
 *      available in the device at the time of the function call are processed
 *      before the statistics is read.
 *
 * This function is NOT re-entrant for the same vport no matter what fsync
 * value is.
 * This function is NOT re-entrant for the same Device when fsync is true.
 * This function is re-entrant for the same Device when fsync is false.
 * This function is re-entrant for different Devices.
 *
 * If fsync is set to true then this function cannot be called concurrently
 * with any other function of the SecY API which also takes fsync parameter set
 * to true for the same Device.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_ifc_statistics_e_get(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                  const unsigned int vport,
                                  bcm_plp_secy_ifc_stat_e_t *stat_p,
                                  const unsigned char fsync);

/*! \brief bcm_plp_secy_ifc_statistics_i_get
 *
 * Reads ingress interface statistics from a SecY device instance identified
 * by macsec_side parameter.
 *
 * Note: This function can be called for the device that has been initialized
 *       for the ingress or combined egress/ingress role.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param vport (input)
 *      vport for which the interface statistics must be read.
 *
 * @param stat_p (output)
 *      Pointer to a memory location where the ingress interface statistics
 *      will be stored.
 *
 * @param fsync (input)
 *      If true then this function will ensure that all the packets
 *      available in the device at the time of the function call are processed
 *      before the statistics is read.
 *
 * This function is NOT re-entrant for the same vport no matter what fsync
 * value is.
 * This function is NOT re-entrant for the same Device when fsync is true.
 * This function is re-entrant for the same Device when fsync is false.
 * This function is re-entrant for different Devices.
 *
 * If fsync is set to true then this function cannot be called concurrently
 * with any other function of the SecY API which also takes fsync parameter set
 * to true for the same Device.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_ifc_statistics_i_get(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                  unsigned int vport,
                                  bcm_plp_secy_ifc_stat_i_t *stat_p,
                                  const unsigned char fsync);

/*! \brief bcm_plp_secy_rxcam_statistics_get
 *
 * Reads RxCAM statistics (ingress only) from a SecY device instance
 * identified by macsec_side parameter.
 *
 * Note: This function can be called for the device that has been initialized
 *       for the ingress or combined egress/ingress role.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param scindex (input)
 *      Index of the Secure Channel for which the RxCAM statistics must be
 *      read.
 *
 * @param stats_p (output)
 *      Pointer to a memory location where the ingress RxCAM statistics
 *      will be stored.
 *
 * @param fsync (input)
 *      If true then this function will ensure that all the packets
 *      available in the device at the time of the function call are processed
 *      before the statistics is read.
 *
 * This function is NOT re-entrant for the same scindex no matter what fsync
 * value is.
 * This function is NOT re-entrant for the same Device when fsync is true.
 * This function is re-entrant for the same Device when fsync is false.
 * This function is re-entrant for different Devices.
 *
 * If fsync is set to true then this function cannot be called concurrently
 * with any other function of the SecY API which also takes fsync parameter set
 * to true for the same Device.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_rxcam_statistics_get(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                  const unsigned int scindex,
                                  bcm_plp_secy_rxcam_stat_t *stats_p,
                                  const unsigned char fsync);

/*! \brief bcm_plp_secy_sa_pnthr_summary_checkandclear
 *
 * Reads the values for SA packet number threshold summary registers and clear
 * the bits that are set by hardware. Each bit tell if one SA processed more
 * packets than the threshold set.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param sa_indexes_pp (output)
 *      Pointer to a memory location where the a set of SA indexes whose SA have
 *      processed more than the threshold.
 *
 * @param num_sa_indexes_p (output)
 *      Pointer to a memory location where to save number of SA indexes whose
 *      statistics counters crossed the threshold.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_sa_pnthr_summary_checkandclear(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                           unsigned int **sa_indexes_pp,
                                           unsigned int *num_sa_indexes_p);

/*! \brief bcm_plp_secy_sa_expired_summary_checkandclear
 *
 * Reads the values for SA expired summary registers and clear the bits that are
 * set by hardware. Each bit tell if one SA expired.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param sa_indexes_pp (output)
 *      Pointer to a memory location where the a set of SA indexes whose SA have
 *      processed more than the threshold.
 *
 * @param num_sa_indexes_p (output)
 *      Pointer to a memory location where to save number of SA indexes whose
 *      statistics counters crossed the threshold.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_sa_expired_summary_checkandclear(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                             unsigned int **sa_indexes_pp,
                                             unsigned int *num_sa_indexes_p);

/*! \brief bcm_plp_secy_rules_mtucheck_update
 *
 * Updates rule for outbound MTU checks.
 *
 * API use order:
 *       Rules can be updated for a SecY device instance only after
 *       this device has been initialized via the bcm_plp_secy_device_init()
 *       function.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param scindex (input)
 *      Secure Channel index for which the MTU check rule must be updated.
 *
 * @param mtu_check_rule_p (input)
 *     Pointer to a memory location where the MTU compare rule
 *     for this Secure Channel are stored.
 *
 * This function is re-entrant for the same or different Devices.
 *
 * This function can be called concurrently with any other CfyE or SecY API
 * function for the same or different macsec_side provided the API use order
 * is followed.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_secy_status_t
bcm_plp_secy_rules_mtucheck_update(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                   const unsigned int scindex,
                                   const bcm_plp_secy_sc_rule_mtu_check_t *mtu_check_rule_p);

/*! \brief bcm_plp_secy_channel_statistics_get
 *
 * Reads channel statistics from a SecY device instance identified by macsec_side
 * parameter.
 *
 * Note: This function can be called for the device that has been initialized.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param stats_p (output)
 *      Pointer to a memory location where the channel statistics must be
 *      stored.
 *
 * @param fsync (input)
 *      If true then this function will ensure that all the packets available
 *      in the device at the time of the function call are processed before
 *      the statistics is read.
 *
 * This function is NOT re-entrant for the same Channel no matter what fsync
 * value is.
 * This function is NOT re-entrant for the same Device when fsync is true.
 * This function is re-entrant for the same Device when fsync is false.
 * This function is re-entrant for different Devices.
 *
 * If fsync is set to true then this function cannot be called concurrently
 * with any other function of the SecY API which also takes fsync parameter set
 * to true for the same Device.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 *     BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t
bcm_plp_secy_channel_statistics_get(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                    bcm_plp_secy_channel_stat_t *stats_p,
                                    const unsigned char fsync);

/*! \brief bcm_plp_secy_channel_packets_inflight_get
 *
 * Reads which channels are processing packets (have packets in flight).
 * Note: This function is intended for channel switching
 *
 * API use order:
 *       This function can be called for a SecY device only after this
 *       device has been initialized via the bcm_plp_secy_device_init() function.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_plp_sec phy access
 *
 * @param in_flight_p (output)
 *      Pointer to an indication in which the in flight packets information
 *      must be returned. Each bit represents if channel that is still
 *      processing packets and false if the channel is idle.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 */


bcm_plp_secy_status_t
bcm_plp_secy_channel_packets_inflight_get(char *chip_name, const bcm_plp_sec_phy_access_t *pa,
                                         unsigned int *in_flight_p);

/*! \brief bcm_plp_secy_intr_enable_set
 *
 * This API is used to enables SecY interrupts for specified global an/or channel-specific interrupts
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param secy_intr
 *      secy interrupt structure to send interrupt event list
 *      NOTE: Supported interrupts are mentioned in CHIP specific documentation.
 *      $(CHIP_NAME)/bcm_plp_sec/bcm_plp_secy_api.c : bcm_plp_<chip_name>_secy_intr_enable_set
 *
 * This function is re-entrant for the same or different macsec_side's.
 *
 * This function can be called concurrently with any other CfyE API function
 * for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_secy_status_t bcm_plp_secy_intr_enable_set(char *chip_name, const bcm_plp_sec_phy_access_t *pa, const bcm_plp_secy_intr_t *secy_intr);

/*! \brief bcm_plp_secy_intr_enable_get
 *
 * This API gets the enabled SecY interrupts for specified global an/or channel-specific interrupts.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param secy_intr
 *      secy intrrupt structure to get intrrupt event list
 *      NOTE: Supported interrupts are mentioned in CHIP specific documentation.
 *      $(CHIP_NAME)/bcm_plp_sec/bcm_plp_secy_api.c : bcm_plp_<chip_name>_secy_intr_enable_get
 *
 * This function is re-entrant for the same or different macsec_side's.
 *
 * This function can be called concurrently with any other CfyE API function
 * for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_secy_status_t bcm_plp_secy_intr_enable_get(char *chip_name, const bcm_plp_sec_phy_access_t *pa, bcm_plp_secy_intr_t *secy_intr);

/*! \brief bcm_plp_secy_intr_set
 *
 * This API is used to enables SecY interrupts for specified global an/or channel-specific interrupts
 *
 * @param chip_name
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param secy_intr
 *      secy interrupt structure to send interrupt event list
 *      NOTE: Supported interrupts are mentioned in CHIP specific documentation.
 *      $(CHIP_NAME)/bcm_plp_sec/bcm_plp_secy_api.c : bcm_plp_<chip_name>_secy_intr_enable_set
 *
 * @param enable          Enable/Disable specified interrupt \n
 *                         1 - Enable specified interrupt \n
 *                         0 - Disable specified interrupt \n
 *
 * This function is re-entrant for the same or different macsec_side's.
 *
 * This function can be called concurrently with any other CfyE API function
 * for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_secy_status_t bcm_plp_secy_intr_set(char *chip_name, const bcm_plp_sec_phy_access_t *pa, const bcm_plp_secy_intr_t *secy_intr, const unsigned int enable);

/*! \brief bcm_plp_secy_intr_get
 *
 * This API gets the enabled SecY interrupts for specified global an/or channel-specific interrupts.
 *
 * @param chip_name
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param secy_intr
 *      secy intrrupt structure to get intrrupt event list
 *      NOTE: Supported interrupts are mentioned in CHIP specific documentation.
 *      $(CHIP_NAME)/bcm_plp_sec/bcm_plp_secy_api.c : bcm_plp_<chip_name>_secy_intr_enable_get
 *
 * @param enable          Get Enabled status of specified interrupts in bitmapped form. Bitmapping varies based on the chip. \n
 *                        Refer to $(CHIP_NAME)/bcm_plp_sec/bcm_plp_secy_api.c : bcm_plp_<chip_name>_secy_intr_enable_get \n
 *                         '1' - interrupt is Enabled \n
 *                         '0' - interrupt is Disabled \n
 *
 * This function is re-entrant for the same or different macsec_side's.
 *
 * This function can be called concurrently with any other CfyE API function
 * for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_secy_status_t bcm_plp_secy_intr_get(char *chip_name, const bcm_plp_sec_phy_access_t *pa, bcm_plp_secy_intr_t *secy_intr, unsigned int *enable);

/*! \brief bcm_plp_secy_intr_status_get
 *
 * This API gets the status of SecY interrupts for specified global an/or channel-specific interrupts
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param secy_intr_sts
 *      secy intrrupt structure to get intrrupt event list
 *      NOTE: Supported interrupts are mentioned in CHIP specific documentation.
 *      $(CHIP_NAME)/bcm_plp_sec/bcm_plp_secy_api.c : bcm_plp_<chip_name>_secy_intr_status_get
 *
 * This function is re-entrant for the same or different macsec_side's.
 *
 * This function can be called concurrently with any other CfyE API function
 * for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_CFYE_STATUS_OK : success
 *     BCM_PLP_CFYE_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_secy_status_t bcm_plp_secy_intr_status_get(char *chip_name, const bcm_plp_sec_phy_access_t *pa, bcm_plp_secy_intr_t *secy_intr_sts);


/*! \brief bcm_plp_secy_intr_status_clear
 *
 * This API clears enabled interrupts status of SecY interrupts for specified global an/or channel-specific interrupts
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param secy_intr_clear
 *      secy interrupt structure to send interrupt event_mask list to clear intr status
 *      NOTE: Supported interrupts are mentioned in CHIP specific documentation.
 *      $(CHIP_NAME)/bcm_plp_sec/bcm_plp_secy_api.c : bcm_plp_<chip_name>_secy_intr_status_clear
 *
 * This function is re-entrant for the same or different macsec_side's.
 *
 * This function can be called concurrently with any other SecY API function
 * for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_secy_status_t bcm_plp_secy_intr_status_clear(bcm_plp_sec_phy_access_t *pa, const bcm_plp_secy_intr_t *secy_intr_clear);

/*! \brief bcm_plp_secy_event_status_get
 *
 * This API gets the raw status of SecY interrupts for specified global an/or channel-specific interrupts
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param secy_event_sts
 *      secy intrrupt structure to get intrrupt event_mask list
 *      NOTE: Supported interrupts are mentioned in CHIP specific documentation.
 *      $(CHIP_NAME)/bcm_plp_sec/bcm_plp_secy_api.c : bcm_plp_<chip_name>_secy_event_status_get
 *
 * This function is re-entrant for the same or different macsec_side's.
 *
 * This function can be called concurrently with any other SecY API function
 * for the same or different macsec_side.
 *
 * @return
 *     BCM_PLP_SECY_STATUS_OK : success
 *     BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_secy_status_t bcm_plp_secy_event_status_get(bcm_plp_sec_phy_access_t *pa, bcm_plp_secy_intr_t *secy_event_sts);

/*! \brief bcm_plp_secy_sa_index_get
 *
 * Gets the SA index from an SA, using the SA handle.
 *
 * @pre API use order:\n
 *      This function may be called for the SA Handle obtained via
 *      the secy_sa_add() function for the same macsec_side.
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param [in] sa_handle
 *      SA handle of the SA to get the index from.
 *
 * @param [out] sa_index_p
 *      Pointer to a memory location where the SA index will be stored.
 *
 * @param [out] sc_index_p
 *      Pointer to a memory location where the SC index will be stored.
 *
 * This function is re-entrant for the same or different Devices.
 *
 * This function can be called concurrently with any other SecY API
 * function for the same or different macsec_side provided the API use order
 * is followed.
 *
 * @return BCM_PLP_SECY_STATUS_OK : success\n
 * @return BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_secy_status_t bcm_plp_secy_sa_index_get(bcm_plp_sec_phy_access_t *pa, const bcm_plp_secy_sa_handle_t sa_handle, unsigned int * const sa_index_p, unsigned int * const sc_index_p);


/*! \brief bcm_plp_secy_sa_handle_get
 *
 * Gets the SA handle from an SA, using the SA index.
 *
 * @pre API use order:\n
 *      This function can be called after the function bcm_plp_secy_device_init()
 *      is called.
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param [in] sa_index
 *      Secure Association index for which the SA handle must be returned.
 *
 * @param [out] sa_handle_p
 *     Pointer to a memory location where the SA handle will be stored.
 *
 * This function is re-entrant for the same or different Devices.
 *
 * This function can be called concurrently with any other SecY API
 * function for the same or different macsec_side provided the API use order
 * is followed.
 *
 * @return BCM_PLP_SECY_STATUS_OK : success\n
 * @return BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 */

bcm_plp_secy_status_t bcm_plp_secy_sa_handle_get(bcm_plp_sec_phy_access_t *pa, const unsigned int sa_index, bcm_plp_secy_sa_handle_t * const sa_handle_p);

/*! bcm_plp_secy_device_update
 *
 * This function updates the secy device control settings
 * for the specified channel.
 *
 * The BCM_PLP_SECY_EVENT_STAT_SA_THR, BCM_PLP_SECY_EVENT_STAT_SECY_THR,
 * BCM_PLP_SECY_EVENT_STAT_IFC_THR, BCM_PLP_SECY_EVENT_STAT_IFC1_THR, BCM_PLP_SECY_EVENT_STAT_RXCAM_THR
 * and BCM_PLP_SECY_EVENT_STAT_CHAN_THR events can be configured via the
 * bcm_plp_secy_device_params_t:stat_control_p data structure by specifying the packet
 * counter threshold to be reached in order for all events to be generated by
 * the SecY Engine.\n
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param [in] control_p
 *      Pointer to the memory location where the control parameters
 *      are stored, see bcm_plp_secy_device_params_t.
 *
 * @return BCM_PLP_SECY_STATUS_OK : success
 * @return BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 * @return BCM_PLP_SECY_INTERNAL_ERROR : failure
 */
bcm_plp_secy_status_t bcm_plp_secy_device_update(bcm_plp_sec_phy_access_t *pa, const bcm_plp_secy_device_params_t * const control_p);

/*! bcm_plp_secy_build_transform_record 
 *
 * This function used to build transform record for SA with specified settings
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param [in] params
 *      Pointer to the memory location where the sa build parameters
 *      are stored, see bcm_plp_sa_builder_params_t.
 *
 * @param sa_buffer_p
 *     Pointer to the memory location where the sa transform record parameters are stored 
 *     NOte: MUST pass 24 words of size of unsigned int allocated memory 
 *
 * @return BCM_PLP_SECY_STATUS_OK : success
 * @return BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 * @return BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_sa_builder_status_t bcm_plp_secy_build_transform_record(bcm_plp_sec_phy_access_t *pa, bcm_plp_sa_builder_params_t *params, unsigned int *sa_buffer_p);

/*! bcm_plp_secy_sa_window_size_update
 *
 * This function used to Updates the Window Size field for an inbound SA.
 *
 * API use order:
 *      This function may be called for the SAHandle obtained via the
 *      bcm_plp_secy_sa_add() function for the same macsec_side.
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param [in] sa_handle
 *      SA handle of the SA to be updated.
 *
 * @param [in] window_size
 *      32-bit integer representing the anti-replay window size.
 *
 * This function is NOT re-entrant for the same macsec_side.\n
 * This function is re-entrant for different macsec_side's.\n
 *
 * This function cannot be called concurrently with the bcm_plp_secy_sa_remove()
 * function for the same macsec_side.\n
 * This function can be called concurrently with any other SecY API
 * function for the same or different macsec_side.
 *
 * @return BCM_PLP_SECY_STATUS_OK : success
 * @return BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 * @return BCM_PLP_SECY_INTERNAL_ERROR : failure
 */

bcm_plp_secy_status_t bcm_plp_secy_sa_window_size_update(bcm_plp_sec_phy_access_t *pa, const bcm_plp_secy_sa_handle_t sa_handle, const unsigned int window_size);

/*! \brief bcm_plp_mac_sec_burst_reg_value_get
 *
 * This API is used to perform burst reads on PM/TSCF/MACSEC.
 *
 * @pre API use order:\n
 *      This function should be called after bcm_plp_init() is called.
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param [in] reg_acc
 *     register access structure
 *
 * @return BCM_PLP_SECY_STATUS_OK : success\n
 * @return BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 */
int bcm_plp_mac_sec_burst_reg_value_get(bcm_plp_sec_phy_access_t *pa, bcm_plp_sec_reg_access_t *reg_acc);

/*! \brief bcm_plp_mac_sec_burst_reg_value_set
 *
 * This API is used to perform burst writes on PM/TSCF/MACSEC.
 *
 * @pre API use order:\n
 *      This function should be called after bcm_plp_init() is called.
 *
 * @param pa
 *      bcm_sec phy access
 *
 * @param [in] reg_acc
 *     register access structure
 *
 * @return BCM_PLP_SECY_STATUS_OK : success\n
 * @return BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 */
int bcm_plp_mac_sec_burst_reg_value_set(bcm_plp_sec_phy_access_t *pa, bcm_plp_sec_reg_access_t *reg_acc);


/* MAC APIs */
/*! \brief MAC Loopback set
 *
 *	This API is used to sets the MAC outer loopback
 *
 *  @param chip_name       String representing the chip family name \n
 *  @param mac_info        Represents MAC access\n
 *  @param lb_type         Represents MAC LB type \n
 *                         0 - MAC loopback \n
 *  @param enable          Represents Enable/Disable\n
 *                         0 - disable\n
 *                         1 - enable
 * 
 *
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_mac_loopback_set(char* chip_name, bcm_plp_mac_access_t mac_info, bcm_plp_mac_lb_type_t lb_type, unsigned int enable);

/*! \brief MAC Loopback get
 *
 *	This API is used to gets the MAC outer loopback
 *  @param chip_name       String representing the chip family name \n
 *  @param mac_info        Represents MAC access\n
 *  @param lb_type         Represents MAC LB type \n
 *                         0 - MAC loopback \n
 *  @param enable          [OUT] Represents Enable/Disable status\n
 *                         0 - disable\n
 *                         1 - enable 
 * 
 *
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int
bcm_plp_mac_loopback_get(char* chip_name, bcm_plp_mac_access_t mac_info, bcm_plp_mac_lb_type_t lb_type, unsigned int *enable);

/*! \brief Fault Control
 *
 *	This API is used to set the fault control option.
 *
 *  @param chip_name       String representing the chip family name \n
 *  @param mac_info <pre>        Represents MAC access</pre>\n
 *  @param fault_option          Represents the mode of flow control\n
 *                               0 : bcmFaultcontrolTerminateGenerate \n
 *                               1 : bcmFaultcontrolPassthrough  \n
 *
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_fault_option_set(char* chip_name, bcm_plp_mac_access_t mac_info, bcm_plp_mac_fault_option_t fault_option);

/*! \brief Fault Control
 *
 *	This API is used to gets enable or disable status of fault control.
 *
 *  @param chip_name             String representing the chip family name \n
 *  @param mac_info <pre>        Represents MAC access</pre>\n
 *  @param fault_option          Represents the mode of flow control\n
 *                               0 : bcmFaultcontrolTerminateGenerate \n
 *                               1 : bcmFaultcontrolPassthrough  \n
 *
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_fault_option_get(char* chip_name, bcm_plp_mac_access_t mac_info, bcm_plp_mac_fault_option_t *fault_option);

/*! \brief Flow Control
 *
 *	This API is used to sets the flow control option.
 *
 *  @param chip_name             String representing the chip family name \n
 *  @param mac_info <pre>        Represents MAC access</pre>\n
 *  @param flow_control_option   Represents the mode of flow control\n
 *                               0 : bcmFlowcontrolTerminateGenerate \n
 *                               1 : bcmFlowcontrolPassthrough  \n
 *
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_flow_control_set(char* chip_name, bcm_plp_mac_access_t mac_info, bcm_plp_mac_flow_control_t flow_control_option);


/*! \brief Flow Control
 *
 *	This API is used to gets enable or disable status of flow control.
 *
 *  @param chip_name             String representing the chip family name \n
 *  @param mac_info <pre>        Represents MAC access</pre>\n
 *  @param flow_control_option   Represents the mode of flow control\n
 *                               0 : bcmFlowcontrolTerminateGenerate \n
 *                               1 : bcmFlowcontrolPassthrough  \n
 *
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_flow_control_get(char* chip_name, bcm_plp_mac_access_t mac_info, bcm_plp_mac_flow_control_t *flow_control_option);

/*! \brief Store & Forward mode
 *
 *  This API is used to enable or disable store & forward mode.
 *
 *  @param chip_name       String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access</pre>\n
 *  @param enable          Enable/Disable store & forward mode\n
 *                          1 - Enable\n
 *                          0 - Disable \n
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_store_and_forward_mode_set(char* chip_name, bcm_plp_mac_access_t mac_info, int enable);

/*! \brief Store & Forward mode
 *
 *  This API is used to gets the enable or disable status of store & forward mode.
 *
 *  @param chip_name       String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access</pre>\n
 *  @param is_enabled      [OUT]enable/Disable store & forward mode\n
 *                          1 - Enable\n
 *                          0 - Disable \n
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_store_and_forward_mode_get(char* chip_name, bcm_plp_mac_access_t mac_info, int *is_enabled);

/*! \brief 64-bit Register Write
 *
 *  This API is used to perform 64-bit register write.
 *
 *  @param chip_name       String representing the chip family name \n
 *  @param phy_info <pre>   Represents PHY access\n
 *  @param devaddr         device address\n 1 - PMA/PMD \n 7 - AN \n 30 - user
 *  @param regaddr         Register address of the device
 *  @param data            64-bit Value to be written to Register    </pre>
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_reg64_value_set(char* chip_name, bcm_plp_access_t phy_info, unsigned int devaddr, unsigned int regaddr, plp_uint64_t data);

/*! \brief 64-bit Register Read
 *
 *  This API is used to read the specified register address.
 *
 *  @param chip_name       String representing the chip family name \n
 *  @param phy_info      <pre> Represents PHY access\n
 *  @param devaddr         device address\n 1 - PMA/PMD \n 7 - AN \n 30 - user
 *  @param regaddr         Register address to read
 *  @param data            [OUT] Value of the specified register    </pre>
 *
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_reg64_value_get(char* chip_name, bcm_plp_access_t phy_info, unsigned int devaddr, unsigned int regaddr, plp_uint64_t *data);

/*! \brief Cleanup the PortMACRO.
 *
 *  This API cleanup the allocated PM SW database and this API needs to be called before bcm_plp_<chipname>_cleanup.
 *
 *  @param chip_name       String representing the chip family name \n
 *  @param mac_info  <pre> Represents MAC access\n
 * </pre>
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_cleanup(char* chip_name, bcm_plp_mac_access_t mac_info);

/*! \brief Configures Max packet size 
 *
 *	This API is used to configure maximum packet size in receive direction, exclusive of preamble & CRC in strip mode. Packets greater than this size are truncated to this value.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access\n
 *  @param pkt_size        Represents max packet size </pre>
 *	       
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_max_packet_size_set(char* chip_name, bcm_plp_mac_access_t mac_info, int pkt_size);

/*! \brief Gets configure Max packet size 
 *
 *	This API is used to get configured maximum packet size in receive direction of a port. 
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access\n
 *  @param pkt_size        output, Represents max packet size </pre>
 *	       
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_max_packet_size_get(char* chip_name, bcm_plp_mac_access_t mac_info, int *pkt_size);

/*! \brief Configures RUNT threshold 
 *
 *	This API is used to configure RUNT threshold, below which the packets are dropped (CDC mode) or marked as runt (Low latency mode). Should be programmed <= 96 bytes (decimal)
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access\n
 *  @param threshold       Represents RUNT threshold </pre>
 *	       
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_runt_threshold_set(char* chip_name, bcm_plp_mac_access_t mac_info, int threshold);

/*! \brief Gets configured RUNT threshold 
 *
 *	This API is used to gets the configured RUNT threshold value. 
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access\n
 *  @param threshold       output, Represents RUNT threshold </pre>
 *	       
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_runt_threshold_get(char* chip_name, bcm_plp_mac_access_t mac_info, int *threshold);

/*! \brief Sets Pad threshold
 *
 *	This API is used to configure pad threshold value, If padding is enabled, packets smaller than PAD_THRESHOLD are padded to this size. This must be set to a value >= 36 (decimal) and <= 96 (decimal)
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access\n
 *  @param pad_size       Represents value of padding </pre>
 *	       
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_pad_size_set(char* chip_name, bcm_plp_mac_access_t mac_info, int pad_size);

/*! \brief Gets Pad threshold
 *
 *	This API is used to gets the configured pad threshold value. 
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access\n
 *  @param pad_size        output, Represents padded value </pre>
 *	       
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_mac_pad_size_get(char* chip_name, bcm_plp_mac_access_t mac_info, int *pad_size);

/*! \brief Configures TX MAC SA
 *
 *	This API is used to configure TX MAC Source Address for PAUSE/PFC packets generated by the MAC. 
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access\n
 *  @param mac_sa          Represents TX mac SA </pre>
 *	       
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_tx_mac_sa_set(char* chip_name, bcm_plp_mac_access_t mac_info, unsigned char mac_sa[6]);

/*! \brief Gets TX MAC SA
 *
 *	This API is used to gets configured TX MAC SA. 
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access\n
 *  @param mac_sa          output, Represents TX mac SA </pre>
 *	       
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_tx_mac_sa_get(char* chip_name, bcm_plp_mac_access_t mac_info, unsigned char mac_sa[6]);

/*! \brief Configures RX MAC SA
 *
 *	This API is used to configure RX MAC Source Address recognized for MAC control packets in addition to the standard.
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access\n
 *  @param mac_sa          Represents RX mac SA </pre>
 *	       
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_rx_mac_sa_set(char* chip_name, bcm_plp_mac_access_t mac_info, unsigned char mac_sa[6]);

/*! \brief Gets RX MAC SA
 *
 *	This API used to gets configured RX MAC SA. 
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access\n
 *  @param mac_sa          output, Represents RX mac SA </pre>
 *	       
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_rx_mac_sa_get(char* chip_name, bcm_plp_mac_access_t mac_info, unsigned char mac_sa[6]);

/*! \brief Configures average IPG
 *
 *	This API is used to configure Average interpacket gap must be programmed >= 8. Per packet IPG will vary based on DIC for 10G+ speeds. If WAN mode IPG throttling is enabled, this must be set to a value <= 64
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access\n
 *  @param avg_ipg         Represents average IPG </pre>
 *	       
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_tx_avg_ipg_set(char* chip_name, bcm_plp_mac_access_t mac_info, int avg_ipg);

/*! \brief Gets configured average IPG
 *
 *	This API is used to gets configured average IPG. 
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access\n
 *  @param avg_ipg         output, Represents average IPG </pre>
 *	       
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_tx_avg_ipg_get(char* chip_name, bcm_plp_mac_access_t mac_info, int *avg_ipg);

/*! \brief configure tx preamble 
 *
 *	This API is used to configure number of preamble bytes for transmit IEEE packets, this value should include the KSOP & SFD character as well
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access\n
 *  @param preamble_length Represents Tx preamble length </pre>
 *	       
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_tx_preamble_length_set(char* chip_name, bcm_plp_mac_access_t mac_info, int preamble_length);

/*! \brief Gets configured tx preamble 
 *
 *	This API is used to gets configured TX preamble. 
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access\n
 *  @param preamble_length output, Represents Tx preamble length </pre>
 *	       
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_tx_preamble_length_get(char* chip_name, bcm_plp_mac_access_t mac_info, int *preamble_length);

/*! \brief configures frame drop setting
 *
 *  This API is used to configure Control/Pause/PFC frame drop setting for INGRESS/EGRESS datapath
 *
 *  @param chip_name
 *      String representing the chip family name \n
 *  @param mac_info        Represents MAC access\n
 *                         Configure data_path_dir(bcm_plp_data_path_direction_t) to select direction of datapath:\n
 *                         NONE = 0,\n
 *                         Egress 1,\n
 *                         Ingress 2,\n
 *                         EgressIngress 3 , \n
 *  @param frame [IN]
 *          None Frame         : 0 - bcmplpFrameNONE
 *          Control Frame      : 1 - bcmplpFrameControl
 *          Pause Frame        : 2 - bcmplpFramePAUSE
 *          PFC Frame          : 3 - bcmplpFramePFC
 *  @param enable [IN]
 *          Disable Frame Drop : 0
 *          Enable Frame Drop  : 1
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_configure_frame_drop_set(char* chip_name, bcm_plp_mac_access_t mac_info, bcm_plp_mac_frame_select_t frame,unsigned int enable);

/*! \brief Gets configured frame drop setting
 *
 *  This API is used to get configured Control/Pause/PFC frame drop setting for INGRESS/EGRESS datapath
 *
 * @param chip_name
 *      String representing the chip family name \n
 *  @param mac_info        Represents MAC access\n
 *                         Configure data_path_dir(bcm_plp_data_path_direction_t) to select direction of datapath:\n
 *                         NONE = 0,\n
 *                         Egress 1,\n
 *                         Ingress 2,\n
 *  @param frame [IN]
 *          None Frame         : 0 - bcmplpFrameNONE
 *          Control Frame      : 1 - bcmplpFrameControl
 *          Pause Frame        : 2 - bcmplpFramePAUSE
 *          PFC Frame          : 3 - bcmplpFramePFC
 *  @param enable [OUT]
 *          Disable Frame Drop : 0
 *          Enable Frame Drop  : 1
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_configure_frame_drop_get(char* chip_name, bcm_plp_mac_access_t mac_info, bcm_plp_mac_frame_select_t frame,unsigned int * enable);


/*! \brief configures pause control 
 *
 *	This API is used to enable detection of pause frames in the receive/transmit direction and to pause/resume the transmit/receive data path.
 *
 *  @param chip_name          
 *      String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access\n
 *  @param pause_control   
 *          rx_enable          : Enable RX pause 
 *          tx_enable          : Enable Tx pause
 *          refresh_timer      : use -1 for disable this feature; 
 *                               Threshold for pause timer to cause XOFF to be resent 
 *          xoff_timer         : Time value sent in the Timer Field for classes in XOFF state </pre> 
 *	       
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_pause_control_set(char* chip_name, bcm_plp_mac_access_t mac_info, bcm_plp_mac_pause_control_t pause_control);

/*! \brief Gets configured pause control 
 *
 * This API is used to configure the detection/generation of PFC control in transmit and receive directions. 
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access\n
 *  @param pause_control   output,
 *          rx_enable          : Enable RX pause 
 *          tx_enable          : Enable Tx pause
 *          refresh_timer      : use -1 for disable this feature; 
 *                               Threshold for pause timer to cause XOFF to be resent 
 *          xoff_timer         : Time value sent in the Timer Field for classes in XOFF state </pre> 
 *	       
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_pause_control_get(char* chip_name, bcm_plp_mac_access_t mac_info, bcm_plp_mac_pause_control_t *pause_control);

/*! \brief configures PFC control 
 *
 *	This API is used to configure detection/Generation of PFC control in transmit and recive direction
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access\n
 *  @param pfc_ctrl   
 *          rx_enable    : Enable PFC Rx
 *           tx_enable   : Enable PFC Tx
 *           stats_en    : Enable PFC counters 
 *           force_xon   : Instructs MAC to send Xon message to all classes of service 
 *           refresh_timer :  use -1 for disable this feature; Threshold for pause timer to cause XOFF to be resent 
 *           xoff_timer  : Time value sent in the Timer Field for classes in XOFF state </pre> 
 *	       
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_pfc_control_set(char* chip_name, bcm_plp_mac_access_t mac_info, bcm_plp_mac_pfc_control_t pfc_ctrl);

/*! \brief Gets configured PFC control 
 *
 *	This API is used to gets configured PFC control. 
 *
 * @param chip_name          
 *      String representing the chip family name \n
 *  @param mac_info <pre>  Represents MAC access\n
 *  @param pfc_ctrl       output,
 *          rx_enable    : Enable PFC Rx
 *           tx_enable   : Enable PFC Tx
 *           stats_en    : Enable PFC counters 
 *           force_xon   : Instructs MAC to send Xon message to all classes of service 
 *           refresh_timer :  use -1 for disable this feature; Threshold for pause timer to cause XOFF to be resent 
 *           xoff_timer  : Time value sent in the Timer Field for classes in XOFF state </pre>
 *	       
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */

int bcm_plp_mac_pfc_control_get(char* chip_name, bcm_plp_mac_access_t mac_info, bcm_plp_mac_pfc_control_t *pfc_ctrl);

/*! \brief Dump PM Diag information 
 *
 *	This API is used to dump PM diagnostic information
 *
 *  @param mac_info  Represents MAC access\n
 *
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_mac_diagnostic_dump(bcm_plp_mac_access_t mac_info);

/*! \brief  Get Enable/Disable state of MAC Tx/Rx of a port
 *
 *	This API is used to get Enable/Disable state of MAC transmitter or MAC receiver of a port 
 *	on the specified interface side.
 *
 *  @param mac_info  Represents MAC access\n
 *  @param tx_rx     Represents MAC Transmitter or Receiver
 *                   0 : Represents MAC Transmitter
 *                   1 : Represents MAC Receiver
 *  @param enable_disable  [Out]  Represents enable/disable of Tx/Rx
 *                   0 : Disables Tx/Rx
 *                   1 : Enables Tx/Rx
 *
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_port_enable_get(bcm_plp_mac_access_t mac_info, int tx_rx, int *enable_disable);

/*! \brief  Enable/Disable MAC Tx/Rx of a port
 *
 *	This API is used to Enable/Disable MAC transmitter or MAC receiver of a port 
 *	on the specified interface side.
 *
 *  @param mac_info  Represents MAC access\n
 *  @param tx_rx     Represents MAC Transmitter or Receiver
 *                   0 : Represents MAC Transmitter
 *                   1 : Represents MAC Receiver
 *  @param enable_disable  Represents enable/disable of Tx/Rx
 *                   0 : Disables Tx/Rx
 *                   1 : Enables Tx/Rx
 *
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_port_enable_set(bcm_plp_mac_access_t mac_info, int tx_rx, int enable_disable);

/*! \brief  Datapath flushing 
 *
 *	This API is used to flush datapath on ingress/egress direction
 *
 *  @param mac_info  Represents MAC access\n
 *                   NOTE: use phy_info(data_path_dir) to choose direction.
 *
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_datapath_flush(bcm_plp_mac_access_t mac_info);

/*! \brief Dump PCS information 
 *
 *	This API is used to dump PCS diagnostics information
 *
 *  @param mac_info  Represents MAC access\n
 *
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_pcs_diagnostic_dump(bcm_plp_mac_access_t mac_info);

/*! \brief bcm_plp_cfye_device_config_get
 *
 *  This function reads the classification device control settings that can be set by
 *  bcm_plp_cfye_device_update for the specified channel.
 *
 *  @param pa (input)
 *      bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *  @param control_p (output)
 *      Pointer to the memory location where the control parameters are stored, see bcm_plp_cfye_device_t.
 *
 *  The caller must initialize pointers within this structure to point to memory locations
 *  where the appropriate data structures can be stored. Alternatively the application can
 *  set some pointers within this structure to NULL and then this function will not read the corresponding configuration information.
 *
 *  This function is re-entrant for the same or different PHY Devices.
 *  This function cannot be called concurrently with bcm_plp_cfye_device_update() for the same PHY Device.
 *  It can be called concurrently with any other function for the same PHY Device or with any function for a different PHY Device.
 *
 *  @return
 *      BCM_PLP_CFYE_STATUS_OK: success
 *      BCM_PLP_CFYE_ERROR_BAD_PARAMETER: incorrect input parameter.
 *      BCM_PLP_CFYE_INTERNAL_ERROR: failure
 */

bcm_plp_cfye_status_t bcm_plp_cfye_device_config_get(bcm_plp_sec_phy_access_t *pa, const bcm_plp_cfye_device_t *control_p);

 /*! \brief bcm_plp_cfye_device_status_get
 *   This function reads the Device status and clears any error conditions.
 *
 *   @param pa (input)
 *       bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *   @param device_status_p (output)
 *       Data structure in which to return the device status.
 *
 *   This function is re-entrant for the same or different Devices.
 *   This function cannot be called concurrently with bcm_plp_cfye_device_update() for the same Device.
 *   It can be called concurrently with any other function for the same Device or with any function for a different Device.
 *
 *   @return
 *       BCM_PLP_CFYE_STATUS_OK: success
 *       BCM_PLP_CFYE_ERROR_BAD_PARAMETER: incorrect input parameter
 *       BCM_PLP_CFYE_INTERNAL_ERROR: failure
 *
 */
bcm_plp_cfye_status_t bcm_plp_cfye_device_status_get(bcm_plp_sec_phy_access_t *pa, bcm_plp_cfye_device_status_t * const device_status_p);

 /*! \brief bcm_plp_cfye_channel_bypass_get
 *    Read the current channel low-latency bypass setting.
 *
 *    @pre API use order:
 *        This function can be called for a CfyE device only after this device has been initialized via the
 *        bcm_plp_cfye_device_init() function.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param fbypass_p (output)
 *        Pointer to a unsigned char indication in which the setting must be returned true
 *        if channel is set to low-latency bypass, false if channel is set for normal operation.
 *
 *    This function is re-entrant for the same or different Devices.
 *    This function can be called concurrently with any other CfyE API function for the same or
 *    different PHY Device provided the API use order is followed.
 *
 *    @return
 *        BCM_PLP_CFYE_STATUS_OK: success
 *        BCM_PLP_CFYE_ERROR_BAD_PARAMETER: incorrect input parameter.
 *
 */
bcm_plp_cfye_status_t bcm_plp_cfye_channel_bypass_get(bcm_plp_sec_phy_access_t *pa, unsigned char *fbypass_p);

 /*! \brief bcm_plp_cfye_channel_bypass_set
 *    Configure channel for low-latency bypass.
 *    @pre API use order:
 *        This function can be called for a CfyE device only after this device has been initialized via the
 *        bcm_plp_cfye_device_init() function.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param fbypass (input)
 *        true if channel is set to low-latency bypass, false if channel is set for normal operation.
 *
 *    This function is re-entrant for the same or different Devices.
 *    This function can be called concurrently with any other CfyE API function for the same or different PHY Device provided the API use order is followed.
 *
 *    @return
 *        BCM_PLP_CFYE_STATUS_OK: success
 *        BCM_PLP_CFYE_ERROR_BAD_PARAMETER: incorrect input parameter.
 */

bcm_plp_cfye_status_t bcm_plp_cfye_channel_bypass_set(bcm_plp_sec_phy_access_t *pa, const unsigned char fbypass);

 /*! \brief bcm_plp_cfye_statistics_tcam_get
 *    This function reads the classification device statistics.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param stat_index (input)
 *        The statistics counter index (number) to read the statistics for.
 *    @param stat_p (output)
 *        Pointer to the memory location where the device statistics counter identified by stat_index will be stored.
 *    @param fsync (input)
 *        If true then this function will ensure that all the packets available in the device at the time of the function call are processed before the statistics is read.
 *
 *    This function is NOT re-entrant for the same Device when fsync is true.
 *    This function is re-entrant for the same Device when fsync is false.
 *    This function is re-entrant for different Devices.
 *
 *    If fsync is set to true then this function cannot be called concurrently with any other function of the CfyE API which also takes fsync parameter set to true for the same PHY Device.
 *
 *    @return
 *        BCM_PLP_CFYE_STATUS_OK: success
 *        BCM_PLP_CFYE_ERROR_BAD_PARAMETER: incorrect input parameter.
 *
 */
bcm_plp_cfye_status_t bcm_plp_cfye_statistics_tcam_get(bcm_plp_sec_phy_access_t *pa, const unsigned int stat_index, bcm_plp_cfye_statistics_tcam_t *const stat_p, const unsigned char fsync);

 /*! \brief bcm_plp_cfye_statistics_summary_tcam_get
 *    Reads the values for one of TCAM counter summary registers.
 *    These counters are only valid when BCM_PLP_CFYE_EVENT_STAT_TCAM_THR event is triggered.
 *    Each bit tells if one corresponding TCAM rule has its statistics counter crossed the configured threshold.
 *    When all the summary bits are cleared the BCM_PLP_CFYE_EVENT_STAT_TCAM_THR event will also be cleared.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param start_offset (input)
 *        Start offset of the TCAM counter summary register to start reading from.
 *    @param summary_p (output)
 *        Pointer to a memory location where the content of the TCAM summary registers will be stored.
 *    @param count (input)
 *        Number of summary registers to read starting from the offset specified by the start_offset parameter.
 *
 *    This function is NOT re-entrant for the same Device for overlapping set of summary registers.
 *    This function is re-entrant for the same Device for non-overlapping set of summary registers.
 *    This function is re-entrant for different Devices.
 *
 *    @return
 *        BCM_PLP_CFYE_STATUS_OK: success
 *        BCM_PLP_CFYE_ERROR_BAD_PARAMETER: incorrect input parameter.
 */
bcm_plp_cfye_status_t bcm_plp_cfye_statistics_summary_tcam_get(bcm_plp_sec_phy_access_t *pa, const unsigned int start_offset, unsigned int *const summary_p, const unsigned int count);

 /*! \brief bcm_plp_cfye_statistics_channel_get
 *    This function reads the classification device per-channel statistics.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param stat_p (output)
 *        Pointer to the memory location where the device statistics counter will be stored.
 *    @param fsync (input)
 *        If true then this function will ensure that all the packets available in the device at the time of the function call are processed before the statistics is read.
 *
 *    This function is NOT re-entrant for the same Device when fsync is true.
 *    This function is re-entrant for the same Device when fsync is false. This function is re-entrant for different Devices.
 *    If fsync is set to true then this function cannot be called concurrently with any other function of the CfyE API which
 *    also takes fsync parameter set to true for the same PHY Device.
 *
 *    @return
 *        BCM_PLP_CFYE_STATUS_OK: success
 *        BCM_PLP_CFYE_ERROR_BAD_PARAMETER: incorrect input parameter.
 */
bcm_plp_cfye_status_t bcm_plp_cfye_statistics_channel_get(bcm_plp_sec_phy_access_t *pa, bcm_plp_cfye_statistics_channel_t *stat_p, const unsigned char fsync);

 /*! \brief bcm_plp_cfye_rule_get
 *    Read a packet matching rule for one classification device instance identified by PHY Device.
 *    @pre API use order:
 *    A rule can be read from a classification device instance only after it has been added with bcm_plp_cfye_rule_add().
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param rule_handle (input)
 *        Rule handle for rule to be read.
 *    @param rule_p (output)
 *        Pointer to a memory location where the data for the rule is stored.
 *    @param fenabled_p (output)
 *        Pointer to a flag indicating whether the rule was enabled.
 *
 *    This function is re-entrant for the same or different Devices.
 *    This function can be called concurrently with any other CfyE API function for the same or different PHY device provided the API use order is followed.
 *    In particular this function can only be called for a valid Rule handle, returned by bcm_plp_cfye_rule_add(), which is not yet removed with bcm_plp_cfye_rule_remove().
 *
 *    @return
 *        BCM_PLP_CFYE_STATUS_OK: success
 *        BCM_PLP_CFYE_ERROR_BAD_PARAMETER: incorrect input parameter.
 *        BCM_PLP_CFYE_INTERNAL_ERROR: failure
 *
 */
bcm_plp_cfye_status_t bcm_plp_cfye_rule_get(bcm_plp_sec_phy_access_t *pa,  const bcm_plp_cfye_rule_handle_t rule_handle, bcm_plp_cfye_rule_t * const rule_p, unsigned char *fenabled_p);


 /*! \brief bcm_plp_cfye_rule_next_get
 *
 *    Returns the next rule Handle that was allocated after a given Rule Handle for a given device.
 *    Use this to produce a list of all allocated rules.
 *    Returns NULL if the given rule handle is the last one allocated.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param current_rule_handle (input)
 *        Rule handle returned by the last call to bcm_plp_cfye_rule_next_get or NULL for the first call to this function.
 *    @param next_rule_handle_p (output)
 *        vPort handle of the next allocated Rule.
 *
 *    This function is re-entrant for the same or different Devices.
 *    Note: a sequence of calls to this function is often performed to obtain the list of all allocated Rules.
 *    During this sequence of calls, no calls to bcm_plp_cfye_rule_add() and bcm_plp_cfye_rule_remove() shall be made
 *    for the same device, otherwise the list is inconsistent or calls may fail.
 *
 *    @return
 *        BCM_PLP_CFYE_STATUS_OK: success
 *        BCM_PLP_CFYE_ERROR_BAD_PARAMETER: incorrect input parameter.
 *        BCM_PLP_CFYE_INTERNAL_ERROR: failure
 *
 */
bcm_plp_cfye_status_t bcm_plp_cfye_rule_next_get(bcm_plp_sec_phy_access_t *pa, const bcm_plp_cfye_rule_handle_t current_rule_handle, bcm_plp_cfye_rule_handle_t * next_rule_handle_p);

 /*! \brief bcm_plp_cfye_rule_vport_next_get
 *
 *    Returns the next rule Handle that was allocated after a given rule handle for a given device
 *    that are bound to a given vPort. Use this to produce a list of all allocated rules.
 *    Returns NULL if the given rule handle is the last one allocated.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param vport_handle (input)
 *        Handle of the vPort for which rules must be found.
 *    @param current_rule_handle (input)
 *        Rule handle returned by the last call to bcm_plp_cfye_rule_next_get or NULL for the first call to this function.
 *    @param next_rule_handle_p (output)
 *        vPort handle of the next allocated rule.
 *
 *    This function is re-entrant for the same or different devices.
 *    Note: a sequence of calls to this function is often performed to obtain the list of all allocated rules.
 *    During this sequence of calls, no calls to bcm_plp_cfye_rule_add() and bcm_plp_cfye_rule_remove() shall be made
 *    for the same device, otherwise the list is inconsistent or calls may fail.
 *
 *    @return
 *        BCM_PLP_CFYE_STATUS_OK: success
 *        BCM_PLP_CFYE_ERROR_BAD_PARAMETER: incorrect input parameter.
 *        BCM_LP_CFYE_INTERNAL_ERROR: failure
 *
 */
bcm_plp_cfye_status_t bcm_plp_cfye_rule_vport_next_get(bcm_plp_sec_phy_access_t *pa, const bcm_plp_cfye_vport_handle_t vport_handle,  const bcm_plp_cfye_rule_handle_t current_rule_handle, bcm_plp_cfye_rule_handle_t *next_rule_handle_p);

 /*! \brief bcm_plp_cfye_diag_device_dump
 *
 *    Provide a diagnostics dump of all global device configuration and status information.
 *    This includes:
 *        - Device limits (number of vPorts, Rules, channels).
 *        - Any information that can be obtained with bcm_plp_cfye_device_config_get() that is not per-channel.
 *        - Device ECC status.
 *        - Various header parser state registers.
 *        - Summary status registers.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *
 *    This function is NOT re-entrant for the same PHY Device. This function is re-entrant for a different PHY Device.
 *    This function cannot be called concurrently with bcm_plp_cfye_device_update for the same device.
 *    This function can be called concurrently with any CfyE API function for a different device.
 *
 *    @return
 *        BCM_PLP_CFYE_STATUS_OK: success
 *        BCM_PLP_CFYE_ERROR_BAD_PARAMETER: incorrect input parameter.
 *        BCM_PLP_CFYE_INTERNAL_ERROR: failure
 *
 */
bcm_plp_cfye_status_t bcm_plp_cfye_diag_device_dump(bcm_plp_sec_phy_access_t *pa);


 /*! \brief bcm_plp_cfye_diag_channel_dump
 *
 *    Provide a diagnostics dump of all per-channel configuration and status information.
 *    This includes:
 *        - All information that can be obtained with bcm_plp_cfye_device_config_get() that is per-channel.
 *        - Per-channel statistics.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param fall_channels (input)
 *        Dump the information of all channels.
 *
 *    This function is NOT re-entrant for the same PHY Device. This function is re-entrant for a different PHY Device.
 *    This function cannot be called concurrently with bcm_plp_cfye_device_update for the same device.
 *    This function can be called concurrently with any CfyE API function for a different device.
 *
 *    @return
 *        BCM_PLP_CFYE_STATUS_OK: success
 *        BCM_PLP_CFYE_ERROR_BAD_PARAMETER: incorrect input parameter.
 *        BCM_PLP_CFYE_INTERNAL_ERROR: failure
 *
 */
bcm_plp_cfye_status_t bcm_plp_cfye_diag_channel_dump(bcm_plp_sec_phy_access_t *pa, const unsigned char fall_channels);

 /*! \brief bcm_plp_cfye_diag_vport_dump
 *    Provide a diagnostics dump of all per-vPort configuration and status information.
 *    This includes:
 *        - vPort policy.
 *        - List of rules associated with this vPort.
 *        - Optionally all information related to those rules.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param vport_handle (input)
 *        vPort handle for which diagnostics information is desired.
 *    @param fall_vports (intput)
 *        Dump the information of all vPorts instead of the one selected with vport_handle.
 *    @param finclude_rule (input)
 *        Dump the information (bcm_plp_cfye_diag_rule_dump) for all Rules associated with this particular vPort.
 *        vport_handle may be a null handle if this parameter is true.
 *
 *    This function is NOT re-entrant for the same PHY Device. This function is re-entrant for a different PHY Device.
 *    This function cannot be called concurrently with bcm_plp_cfye_vport_add(), bcm_plp_cfye_vport_remove(),
 *    bcm_plp_cfye_rule_add() or bcm_plp_cfye_rule_remove() for the same device.
 *    This function can be called concurrently with any CfyE API function for a different device.
 *
 *    @return
 *        BCM_PLP_CFYE_STATUS_OK: success
 *        BCM_PLP_CFYE_ERROR_BAD_PARAMETER: incorrect input parameter.
 *        BCM_PLP_CFYE_INTERNAL_ERROR: failure
 *
 */
bcm_plp_cfye_status_t bcm_plp_cfye_diag_vport_dump(bcm_plp_sec_phy_access_t *pa, const bcm_plp_cfye_vport_handle_t vport_handle, const unsigned char fall_vports, const unsigned char finclude_rule);


 /*! \brief bcm_plp_cfye_diag_rule_dump
 *    Provide a diagnostics dump of all per-SA configuration and status information.
 *    This includes:
 *        - The content of the rule (TCAM contents and vPort policy).
 *        - Flag to indicate whether rule is enabled.
 *        - TCAM statistics.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param rule_handle (input)
 *        Rule handle for which diagnostics information is desired.
 *    @param fall_rules (input)
 *        Dump the information of all Rules instead of the one selected with rule_handle. rule_handle may be a null handle if this parameter is true.
 *
 *    This function is NOT re-entrant for the same PHY Device. This function is re-entrant for a different PHY Device.
 *    This function cannot be called concurrently with bcm_plp_cfye_rule_add() or bcm_plp_cfye_rule_remove() for the same device.
 *    This function can be called concurrently with any CfyE API function for a different device.
 *
 *    @return
 *        BCM_PLP_CFYE_STATUS_OK: success
 *        BCM_PLP_CFYE_ERROR_BAD_PARAMETER: incorrect input parameter.
 *        BCM_PLP_CFYE_INTERNAL_ERROR: failure
 *
 */
bcm_plp_cfye_status_t bcm_plp_cfye_diag_rule_dump(bcm_plp_sec_phy_access_t *pa, const bcm_plp_cfye_rule_handle_t rule_handle, const unsigned char fall_rules);


 /*! \brief bcm_plp_cfye_vport_get
 *
 *    Read the vPort policy of the given vPort.
 *
 *    @pre API use order:
 *        A vPort can be read from a classification device instance only after this vPort has been added to the device via the bcm_plp_cfye_vport_add() function.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param vport_handle (input)
 *        vPort handle for vPort to be updated.
 *    @param vport_p (output)
 *        Pointer to a memory location where the data for the vPort is stored.
 *
 *    This function is re-entrant for the same or different Devices.
 *    This function can be called concurrently with any other CfyE API function for the same or different PHY device
 *    provided the API use order is followed. In particular this function can only be called for a valid vPort handle,
 *    returned by bcm_plp_cfye_vport_add(), which is not yet removed with bcm_plp_cfye_vport_remove().
 *
 *    @return
 *        BCM_PLP_CFYE_STATUS_OK: success
 *        BCM_PLP_CFYE_ERROR_BAD_PARAMETER: incorrect input parameter.
 *        BCM_PLP_CFYE_INTERNAL_ERROR: failure
 *
 */
bcm_plp_cfye_status_t bcm_plp_cfye_vport_get(bcm_plp_sec_phy_access_t *pa, const bcm_plp_cfye_vport_handle_t vport_handle, bcm_plp_cfye_vport_t * const vport_p);


 /*! \brief bcm_plp_cfye_vport_next_get
 *
 *    Returns the next vPort Handle that was allocated after a given vPort Handle for a given device.
 *    Use this together with to produce a list of all allocated vPorts.
 *    Returns NULL if the given vPort handle is the last one allocated.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param current_vport_handle (input)
 *        vPort handle returned by the last call to bcm_plp_cfye_vport_next_get or NULL for the first call to this function.
 *    @param next_vport_handle_p (output)
 *        vPort handle of the next allocated vPort.
 *
 *    This function is re-entrant for the same or different Devices.
 *    Note: a sequence of calls to this function is often performed to obtain the list of all allocated vPorts.
 *    During this sequence of calls, no calls to bcm_plp_cfye_vport_add() and bcm_plp_cfye_vport_remove() shall be made
 *    for the same device, otherwise the list is inconsistent or calls may fail.
 *
 *    @return
 *        BCM_PLP_CFYE_STATUS_OK: success
 *        BCM_PLP_CFYE_ERROR_BAD_PARAMETER: incorrect input parameter.
 *        BCM_PLP_CFYE_INTERNAL_ERROR: failure
 *
 */
bcm_plp_cfye_status_t bcm_plp_cfye_vport_next_get(bcm_plp_sec_phy_access_t *pa, const bcm_plp_cfye_vport_handle_t current_vport_handle, bcm_plp_cfye_vport_handle_t *next_vport_handle_p);


 /*! \brief bcm_plp_cfye_diag_insert_sop
 *
 *    This function inserts an SOP signal into the processing pipeline of the CfyE device. This signal can be used with
 *    bcm_plp_cfye_diag_insert_eop() to clear the processing pipe in case of a fault condition.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *
 *    This function is re-entrant for the same or different devices.
 *    This function can be called concurrently with any other CfyE API function for the same or
 *    different PHY device provided the API use order is followed.
 *
 *    @return
 *        BCM_PLP_CFYE_STATUS_OK: success
 *        BCM_PLP_CFYE_ERROR_BAD_PARAMETER: incorrect input parameter.
 *        BCM_PLP_CFYE_INTERNAL_ERROR: failure
 *
 */
bcm_plp_cfye_status_t bcm_plp_cfye_diag_insert_sop(bcm_plp_sec_phy_access_t *pa);



 /*! \brief bcm_plp_cfye_diag_insert_eop
 *
 *    This function inserts an EOP signal into the processing pipeline of the CfyE device. This signal can be used with
 *    bcm_plp_cfye_diag_insert_sop() to clear the processing pipe in case of a fault condition.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *
 *    This function is re-entrant for the same or different devices.
 *    This function can be called concurrently with any other CfyE API function for the same or
 *    different PHY Device provided the API use order is followed.
 *
 *    @return
 *        BCM_PLP_CFYE_STATUS_OK: success
 *        BCM_PLP_CFYE_ERROR_BAD_PARAMETER: incorrect input parameter.
 *        BCM_PLP_CFYE_INTERNAL_ERROR: failure
 *
 */
bcm_plp_cfye_status_t bcm_plp_cfye_diag_insert_eop(bcm_plp_sec_phy_access_t *pa);


/*! \brief bcm_plp_secy_device_config_get
 *
 *    This function reads the SecY device control settings that can be
 *    controlled by bcm_plp_secy_device_update.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param control_p (output)
 *        Pointer to the memory location where the control parameters are stored, see
 *        bcm_plp_secy_device_params_t. The caller must initialize pointers within this
 *        structure to point to memory locations where the appropriate data structures
 *        can be stored. Alternatively the application can set some pointers within this
 *        structure to NULL and then this function will not read the corresponding configuration
 *        information.
 *
 *    This function is re-entrant for the same or different PHY Devices.
 *    This function cannot be called concurrently with bcm_plp_secy_device_update() or the same PHY Device.
 *    It can be called concurrently with any other function for the same PHY Device or with any function for a different PHY Device.
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *        BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_device_config_get(bcm_plp_sec_phy_access_t *pa, bcm_plp_secy_device_params_t *control_p);


/*! \brief bcm_plp_secy_device_status_get
 *    This function reads the ECC error status counters end resets the error counters to zero.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param device_status_p (output)
 *        Data structure in which to return the device status.
 *
 *    This function is re-entrant for the same or different PHY Devices.
 *    This function cannot be called concurrently with bcm_plp_secy_device_update()
 *    or the same PHY Device. It can be called concurrently with any other function
 *    for the same PHY Device or with any function for a different PHY Device.
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *        BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_device_status_get(bcm_plp_sec_phy_access_t *pa, bcm_plp_secy_device_status_t *device_status_p);


/*! \brief bcm_plp_secy_device_role_get
 *    Read the role of the device (ingress or egress).
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param role_p (output)
 *        The device role.
 *
 *    This function is re-entrant for the same or different devices.
 *    This function can be called concurrently with any other function for the same or different PHY device.
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *        BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_device_role_get(bcm_plp_sec_phy_access_t *pa, bcm_plp_secy_role_t *role_p);


 /*! \brief bcm_plp_secy_diag_device_dump
 *
 *    Provide a diagnostics dump of all global device configuration and status information.
 *    This includes:
 *        - Device limits (number of vPorts, SCs, SAs, channels).
 *        - Any information that can be obtained with bcm_plp_secy_device_config_get() except per-channel information.
 *        - Device ECC status.
 *        - Global packets in-flight status.
 *        - Various header parser state registers.
 *        - Statistics summary status registers.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *
 *    This function is NOT re-entrant for the same PHY Device.
 *    This function is re-entrant for a different PHY Device.
 *    This function cannot be called concurrently with bcm_plp_secy_device_update() for the same device.
 *    This function can be called concurrently with any SecY API function for a different device.
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *        BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_diag_device_dump(bcm_plp_sec_phy_access_t *pa);



 /*! \brief bcm_plp_secy_diag_channel_dump
 *
 *    Provide a diagnostics dump of all per-channel configuration and status information.
 *    This includes:
 *        - Packet in-flight status of this channel.
 *        - All information that can be obtained with bcm_plp_secy_config_get().
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param fall_channels (input)
 *        Dump the information of all channels.
 *
 *    This function is re-entrant for the same or different PHY Device.
 *    This function cannot be called concurrently with bcm_plp_secy_device_update() for the same device.
 *    This function can be called concurrently with any SecY API function for a different device.
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *        BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_diag_channel_dump(bcm_plp_sec_phy_access_t *pa, const unsigned char fall_channels);


 /*! \brief bcm_plp_secy_diag_vport_dump
 *
 *    Provide a diagnostics dump of all per-vPort configuration and status information.
 *    This includes:
 *        - Per-vPort and per-interface statistics.
 *        - Parameters related to the SA which are not in the SA record (stored in SAMFlowCtrl registers),
 *        - For ingress configuration: all RxCAM entries associated with the vPort and up to four SA indexes associated with each SCI.
 *          RxCAM statistics for the entries involved.
 *        - For egress configuration: the SA the index of the egress SA plus the index of any chained SA records.
 *        - Optionally all SA-related information for each of the SAs associated with the vPort.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param vport_id (input)
 *        vPort identifier for which diagnostics information is desired.
 *    @param fall_vports (input)
 *        Dump the information of all vPorts instead of the one selected with vport_id.
 *    @param finclude_sa (input)
 *        Dump the information (bcm_plp_secy_diag_sa_dump) for all SAs associated with this particular vPort.
 *
 *    This function is NOT re-entrant for the same PHY device.
 *    This function is re-entrant for a different PHY device.
 *    This function cannot be called concurrently with bcm_plp_secy_sa_add, bcm_plp_secy_sa_remove or
 *    bcm_plp_secy_sa_chain the same device. This function can be called concurrently with any SecY API function for a different device.
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *        BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_diag_vport_dump(bcm_plp_sec_phy_access_t *pa, const unsigned int vport_id, const unsigned char fall_vports, const unsigned char finclude_sa);


 /*! \brief bcm_plp_secy_diag_sa_dump
 *
 *    Provide a diagnostics dump of all per-SA configuration and status information.
 *    This includes:
 *        - The contents of the SA record.
 *        - Per-SA statistics.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param sa_handle (input)
 *        SA handle for which diagnostics information is desired.
 *    @param fall_sa (input)
 *        As Dump the information of all SAs instead of the one selected with sa_handle.
 *        sa_handle may be a null handle if this parameter is true.
 *
 *    This function is NOT re-entrant for the same PHY device.
 *    This function is re-entrant for a different PHY device.
 *    This function can be called concurrently with any other SecY API function for the same or different PHY device provided
 *    the API use order is followed. In particular this function can only be called for a valid SA handle,
 *    returned by bcm_plp_secy_sa_add() or bcm_plp_secy_sa_chain(), which is not yet removed with bcm_plp_secy_sa_remove().
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *        BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_diag_sa_dump(bcm_plp_sec_phy_access_t *pa,  const bcm_plp_secy_sa_handle_t sa_handle, const unsigned char fall_sa);


 /*! \brief bcm_plp_secy_vport_statistics_clear
 *
 *    Clear the SecY and IFC statistics counters belonging to a given vPort.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param vport (intput)
 *        vPort number for which to clear the statistics
 *
 *    This function is NOT re-entrant for the same Device. This function is re-entrant for different Devices.
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *        BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_vport_statistics_clear(bcm_plp_sec_phy_access_t *pa, unsigned int vport);


 /*! \brief bcm_plp_secy_vport_params_get
 *
 *    Read the SA flow parameters for a given vPort. Unlike bcm_plp_secy_sa_params_get, this function does not depend on
 *    any valid installed SAs for this vPort and it will not return the SCI or AN for an ingress SA.
 *    This function does not read the contents of the SA record, use the bcm_plp_secy_sa_read() function for this.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param vport_id (input)
 *        vPort ID of the parameters to be read.
 *    @param sa_p (output)
 *        Pointer to a memory location where the parameters of the SA are stored.
 *
 *    This function is re-entrant for the same or different devices.
 *    This function can be called concurrently with any other SecY API function for the same or different
 *    PHY device provided the API use order is followed.
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *        BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */

bcm_plp_secy_status_t bcm_plp_secy_vport_params_get(bcm_plp_sec_phy_access_t *pa, const unsigned int vport_id, bcm_plp_secy_sa_t *sa_p);


 /*! \brief bcm_plp_secy_diag_insert_sop
 *
 *    This function inserts an SOP signal into the processing pipeline of the SecY device. This signal can be used with
 *    bcm_plp_secy_diag_insert_eop() to clear the processing pipe in case of a fault condition.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *
 *    This function is re-entrant for the same or different PHY devices.
 *    This function can be called concurrently with any other function for the same or different PHY device.
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *        BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_diag_insert_sop(bcm_plp_sec_phy_access_t *pa);


 /*! \brief bcm_plp_secy_diag_insert_eop
 *
 *    This function inserts an EOP signal into the processing pipeline of the SecY device.
 *    This signal can be used with bcm_plp_secy_diag_insert_sop() to clear the processing pipe in case of a fault condition.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *
 *    This function is re-entrant for the same or different PHY Devices.
 *    This function can be called concurrently with any other function for the same or different PHY Devices.
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *        BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_diag_insert_eop(bcm_plp_sec_phy_access_t *pa);


 /*! \brief bcm_plp_secy_sa_params_get
 *
 *    Read the SA flow parameters for an already added SA for a SecY device instance identified by PHY Device parameter.
 *    This function does not read the contents of the SA record, use the bcm_plp_secy_sa_read() function for this.
 *
 *    @pre API use order:
 *        This function may be called for the sa_handle obtained via the bcm_plp_secy_sa_add() function for the same PHY Device.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param sa_handle (input)
 *        SA handle of the SA to be read.
 *    @param sa_p (output)
 *        Pointer to a memory location where the parameters of the SA are stored.
 *    @param scindex_p (output)
 *        Pointer to a memory location where the SCI of an inbound SA will be stored. This is only used for inbound MACsec SAs.
 *
 *    This function is re-entrant for the same or different devices.
 *    This function can be called concurrently with any other SecY API function for the same or different PHY device provided
 *    the API use order is followed. In particular this function can only be called for a valid SA handle, returned by
 *    bcm_plp_secy_sa_add() or bcm_plp_secy_sa_chain(), which is not yet removed with bcm_plp_secy_sa_remove().
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *        BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_sa_params_get(bcm_plp_sec_phy_access_t *pa, const bcm_plp_secy_sa_handle_t sa_handle, bcm_plp_secy_sa_t *sa_p, unsigned char *scindex_p);



 /*! \brief bcm_plp_secy_sa_vport_index_get
 *
 *    Read the vPort index of a given SA handle.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param sa_handle (input)
 *        SA handle of the SA.
 *    @param vport_p (output)
 *        The vPort associated with the SA.
 *
 *    This function is re-entrant for the same or different devices.
 *    This function can be called concurrently with any other SecY API function for the same or different PHY device
 *    provided the API use order is followed. In particular this function can only be called for a valid SA handle,
 *    returned by bcm_plp_secy_sa_add() or bcm_plp_secy_sa_chain(), which is not yet removed with bcm_plp_secy_sa_remove().
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *        BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_sa_vport_index_get(bcm_plp_sec_phy_access_t *pa, const bcm_plp_secy_sa_handle_t sa_handle, unsigned int *vport_p);


 /*! \brief bcm_plp_secy_sa_next_get
 *
 *    Returns the next SA Handle that was allocated after a given SA Handle for a given device. Use this function to produce a list of all allocated SAs.
 *    Returns NULL if the given SA handle is the last one allocated.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param current_sa_handle (input)
 *        SA handle returned by the last call to bcm_plp_secy_sa_next_get. Set current_sa_handle.p to NULL for the first call.
 *    @param next_sa_handle_p (output)
 *        SA handle of the next allocated SA.
 *
 *    This function is re-entrant for the same or different Devices.
 *    Note: a sequence of calls to this function is often performed to obtain the list of all allocated SAs. During this sequence of calls,
 *    no calls to bcm_plp_secy_sa_add(), bcm_plp_secy_sa_chain() and bcm_plp_secy_sa_remove() shall be made for the same device, otherwise the list is inconsistent or calls may fail.
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *        BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_sa_next_get(bcm_plp_sec_phy_access_t *pa, const bcm_plp_secy_sa_handle_t current_sa_handle, bcm_plp_secy_sa_handle_t *next_sa_handle_p);

 /*! \brief bcm_plp_secy_sa_chained_get
 *
 *    Return the SA handle of the SA that was chained to the given SA.
 *    Return NULL if no SA handle is chained to the given SA handle.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param current_sa_handle (input)
 *        SA handle of the SA for which to find the chained SA.
 *    @param next_sa_handle_p (output)
 *        SA handle of the chained SA.
 *
 *    This function is re-entrant for the same or different devices.
 *    This function can be called concurrently with any other SecY API function for the same or different PHY device provided the API use order is followed.
 *    In particular this function can only be called for a valid SA handle, returned by bcm_plp_secy_sa_add() or bcm_plp_secy_sa_chain(), which is not yet removed with bcm_plp_secy_sa_remove().
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *        BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_sa_chained_get(bcm_plp_sec_phy_access_t *pa, const bcm_plp_secy_sa_handle_t current_sa_handle, bcm_plp_secy_sa_handle_t *next_sa_handle_p);



 /*! \brief bcm_plp_secy_sa_windowsize_get
 *
 *    Reads the Window Size field for an inbound SA.
 *
 *    @pre API use order:
 *        This function may be called for the sa_handle obtained via the bcm_plp_secy_sa_add() function for the same PHY Device.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param sa_handle (input)
 *        SA handle of the SA to be updated.
 *    @param window_size_p (output)
 *        32-bit integer representing the anti-replay window size.
 *
 *    This function is re-entrant for the same or different PHY devices.
 *    This function cannot be called concurrently with the bcm_plp_secy_sa_remove() function for the same PHY device.
 *    This function can be called concurrently with any other SecY API function for the same or different PHY device.
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *        BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_sa_windowsize_get(bcm_plp_sec_phy_access_t *pa, const bcm_plp_secy_sa_handle_t sa_handle, unsigned int *window_size_p);


 /*! \brief bcm_plp_secy_sa_nextpn_get
 *
 *    Reads the NextPN field for an inbound SA.
 *
 *    @pre API use order
 *        This function may be called for the sa_handle obtained via the bcm_plp_secy_sa_add() function for the same PHY device.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param sa_handle (input)
 *        SA handle of the SA to be updated.
 *    @param next_pn_lo_p (output)
 *        Least significant 32 bits of new NextPN. For 32-bit sequence numbers this is the entire sequence number.
 *    @param next_pn_hi_p (output)
 *        Most significant 32 bits of new NextPN. Only applicable for 64-bit sequence numbers, will not be output for 32-bit sequence numbers.
 *    @param fext_pn_p (output)
 *        Flag to indicate that sequence number is 64-bit.
 *
 *    This function is re-entrant for the same or different PHY devices.
 *    This function cannot be called concurrently with the bcm_plp_secy_sa_remove() function for the same PHY device.
 *    This function can be called concurrently with any other CfyE or SecY API function for the same or different PHY device.
 *
 *    Returns
 *    BCM_PLP_SECY_STATUS_OK: success
 *    BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *    BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_sa_nextpn_get(bcm_plp_sec_phy_access_t *pa, const bcm_plp_secy_sa_handle_t sa_handle, unsigned int *next_pn_lo_p, unsigned int *next_pn_hi_p, unsigned char *fext_pn_p);


 /*! \brief bcm_plp_secy_crypt_auth_bypass_len_get
 *
 *    Read the length of the bypass data during crypt-authenticate operation for a SecY device identified by PHY device.
 *    The bypass data should contain MAC header to be able to classify the packet into the corresponding crypto-authenticate
 *    flow control register and additionally it might include the IV used in the transformation.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param bypass_length_p (output)
 *        The length in bytes of the bypass data.
 *
 *    This function is re-entrant for the same or different PHY devices.
 *    This function can be called concurrently with any other function for the same or different PHY devices.
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_crypt_auth_bypass_len_get(bcm_plp_sec_phy_access_t *pa, unsigned int *bypass_length_p);


 /*! \brief bcm_plp_secy_rules_mtucheck_get
 *
 *    Reads the rule for outbound MTU checks.
 *
 *    @pre API use order:
 *        Rules can be read for a SecY device instance only after this device has been initialized via the
 *        bcm_plp_secy_device_init() function.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param scindex (input)
 *        Secure Channel index for which the MTU check rule must be updated.
 *    @param mtu_check_rule_p (output)
 *        Pointer to a memory location where the MTU compare rule for this Secure Channel are stored.
 *
 *    This function is re-entrant for the same or different devices.
 *    This function can be called concurrently with any other CfyE or SecY API function for the same or different PHY device provided the API use order is followed.
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *
 */

bcm_plp_secy_status_t bcm_plp_secy_rules_mtucheck_get(bcm_plp_sec_phy_access_t *pa, const unsigned int scindex, const bcm_plp_secy_sc_rule_mtu_check_t * const mtu_check_rule_p);

 /*! \brief bcm_plp_secy_sci_next_get
 *
 *    Obtain the next ingress SCI that is associated with a given vPort. Use this function to produce a list of all SCIs associated with a given vPort.
 *
 *    @param pa (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param vport (input)
 *        vPort on which to find the SCI.
 *    @param tmp_handle_p (input, output)
 *        Pointer that represents the last SCI returned by this function. For the first call, pass the address of a pointer variable containing NULL.
 *        For subsequent calls, pass the address of the same variable. The function updates the variable after each call.
 *        The variable will contain non-NULL if a valid SCI is returned; NULL if no more valid SCIs are available.
 *    @param next_sci_p (output)
 *        Pointer to a buffer of 8 bytes where the SCI must be stored.
 *    @param scindex_p (output)
 *        Pointer to a location where the SC index will be stored. Will not be stored if parameter is NULL.
 *
 *    Note: a sequence of calls to this function is often performed to obtain the list of all allocated SAs. During this sequence of calls,
 *    no calls to bcm_plp_secy_sa_add(), bcm_plp_secy_sa_chain() and bcm_plp_secy_sa_remove() shall be made for the same device, otherwise the list is inconsistent or calls may fail.
 *    This function is re-entrant for the same or different Devices.
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *        BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_sci_next_get(bcm_plp_sec_phy_access_t *pa, unsigned int vport, const void **tmp_handle_p, unsigned char *next_sci_p, unsigned int *scindex_p);

 /*! \brief bcm_plp_secy_sa_active_e_get
 *
 *    Return the handle of the currently active egress SA for a given vPort.
 *
 *    @param pa1 (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param vport (input)
 *        vPort number to which the SA applies.
 *    @param active_sa_handle_p (output)
 *        Currently active egress SA for the given vPort.
 *    This function is re-entrant for the same or different devices.
 *    This function can be called concurrently with any other CfyE or SecY API function for the same or different PHY device provided the API use order is followed.
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *        BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_sa_active_e_get(bcm_plp_sec_phy_access_t *pa1, unsigned int vport, bcm_plp_secy_sa_handle_t * const active_sa_handle_p);

 /*! \brief bcm_plp_secy_sa_active_i_get
 *
 *    Return the handles of the currently active ingress SA's for a given vPort and SCI.
 *
 *    @param pa1 (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *    @param vport (input)
 *        vPort number to which the SA applies.
 *    @param sci_p (input)
 *        SCI for which the SA is desired.
 *    @param active_sa_handle_p (output)
 *        Array of four currently active ingress SA for the given vPort, one for each AN
 *        from 0 to 3. Any SA that is not active is represented by NULL.
 *
 *    This function is re-entrant for the same or different devices.
 *    This function can be called concurrently with any other CfyE or SecY API function for the same or different PHY device provided the API use order is followed.
 *
 *    @return
 *        BCM_PLP_SECY_STATUS_OK: success
 *        BCM_PLP_SECY_ERROR_BAD_PARAMETER: incorrect input parameter
 *        BCM_PLP_SECY_INTERNAL_ERROR: failure
 *
 */
bcm_plp_secy_status_t bcm_plp_secy_sa_active_i_get(bcm_plp_sec_phy_access_t *pa1, unsigned int vport, const unsigned char * const sci_p, bcm_plp_secy_sa_handle_t * const active_sa_handle_p);

/*! \brief bcm_plp_secy_sa_statistics_ipsec_i_get
 *
 * Reads ingress SA statistics from a SecY device instance identified by
 * macsec_side parameter.
 *
 * @note This function can be called for the device that has been initialized
 *       for the ingress or combined egress/ingress role.
 *
 * @pre API use order:\n
 *      This function may be called for the sa_handle obtained via
 *      the bcm_plp_secy_sa_add() function for the same macsec_side.
 *
 * @param pa1 (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *
 * @param [in] sa_handle
 *      SA handle of the SA for which the statistics must be read.
 *
 * @param [out] stats_p
 *      Pointer to a memory location where the IPsec ingress SA statistics
 *      will be stored.
 *
 * @param [in] fsync
 *      If true then this function will ensure that all the packets
 *      available in the device at the time of the function call are processed
 *      before the statistics is read.
 *
 * This function is NOT re-entrant for the same sa_handle no matter what fsync value is.\n
 * This function is NOT re-entrant for the same macsec_side when fsync is true.\n
 * This function is re-entrant for the same Devices when fsync is false.\n
 * This function is re-entrant for different Devices.\n
 *
 * If fsync is set to true then this function cannot be called concurrently
 * with any other function of the SecY API which also takes fsync parameter set
 * to true for the same macsec_side.
 *
 * @return BCM_PLP_SECY_STATUS_OK : success
 * @return BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 * @return BCM_PLP_SECY_INTERNAL_ERROR : failure
 * @return other values: device read/write errors.
 */
bcm_plp_secy_status_t bcm_plp_secy_sa_statistics_ipsec_i_get(bcm_plp_sec_phy_access_t *pa1, const bcm_plp_secy_sa_handle_t sa_handle, bcm_plp_secy_sa_stat_ipsec_i_t * const stats_p, const unsigned char fsync);

/*! \brief bcm_plp_secy_secy_statistics_ipsec_e_get
 *
 * Reads egress SecY statistics from a SecY device instance identified by
 * macsec_side parameter.
 *
 * @note This function can be called for the device that has been initialized
 *       for the egress or combined egress/ingress role.
 *
 * @pre API use order:\n
 *      This function may be called for the sa_handle obtained via
 *      the bcm_plp_secy_sa_add() function for the same macsec_side.
 *
 * @param pa1 (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *
 * @param [in] vport
 *      vPort for which the SecY statistics must be read.
 *
 * @param [out] stats_p
 *      Pointer to a memory location where the egress SecY statistics
 *      will be stored.
 *
 * @param [in] fsync
 *      If true then this function will ensure that all the packets
 *      available in the device at the time of the function call are processed
 *      before the statistics is read.
 *
 * This function is NOT re-entrant for the same vPort no matter what fsync
 * value is.\n
 * This function is NOT re-entrant for the same Device when fSync is true.\n
 * This function is re-entrant for the same Device when fSync is false.\n
 * This function is re-entrant for different Devices.\n
 *
 * If fsync is set to true then this function cannot be called concurrently
 * with any other function of the SecY API which also takes fsync parameter set
 * to true for the same Device.
 *
 * @return BCM_PLP_SECY_STATUS_OK : success\n
 * @return BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter\n
 * @return BCM_PLP_SECY_INTERNAL_ERROR : failure
 * @return other values: device read/write errors.
 */
bcm_plp_secy_status_t bcm_plp_secy_secy_statistics_ipsec_e_get(bcm_plp_sec_phy_access_t *pa1, unsigned int vport, bcm_plp_secy_secy_stat_ipsec_e_t* const stats_p, const unsigned char fsync);

/*! \brief bcm_plp_secy_secy_statistics_ipsec_i_get
*
 * Reads ingress SecY statistics from a SecY device instance identified by
 * macsec_side parameter.
 *
 * @note This function can be called for the device that has been initialized
 *       for the ingress or combined egress/ingress role.
 *
 * @pre API use order:\n
 *      This function may be called for the sa_handle obtained via
 *      the bcm_plp_secy_sa_add() function for the same macsec_side.
 *
 * @param pa1 (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *
 * @param [in] vport
 *      vPort for which the SecY statistics must be read.
 *
 * @param [out] stats_p
 *      Pointer to a memory location where the ingress SecY statistics
 *      will be stored.
 *
 * @param [in] fsync
 *      If true then this function will ensure that all the packets
 *      available in the device at the time of the function call are processed
 *      before the statistics is read.
 *
 * This function is NOT re-entrant for the same vPort no matter what fsync
 * value is.\n
 * This function is NOT re-entrant for the same Device when fSync is true.\n
 * This function is re-entrant for the same Device when fSync is false.\n
 * This function is re-entrant for different Devices.\n
 *
 * If fsync is set to true then this function cannot be called concurrently
 * with any other function of the SecY API which also takes fSync parameter set
 * to true for the same Device.
 *
 * @return BCM_PLP_SECY_STATUS_OK : success\n
 * @return BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter\n
 * @return BCM_PLP_SECY_INTERNAL_ERROR : failure
 * @return other values: device read/write errors.
 */
bcm_plp_secy_status_t bcm_plp_secy_secy_statistics_ipsec_i_get(bcm_plp_sec_phy_access_t *pa1, unsigned int vport, bcm_plp_secy_secy_stat_ipsec_i_t * const stats_p, const unsigned char fsync);


/*! \brief bcm_plp_secy_channel_config_update
 *
 * Update the channel configuration mode of the device.
 *
 * @pre  API use order:\n
 *       This function can be called for a SecY device only after this
 *       device has been initialized via the bcm_plp_secy_device_init() function.
 *
 * @param pa1 (input)
 *        bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 *
 * @param [out] channel_config_p
 *      Pointer to the channel configuration.
 *
 * This function is re-entrant for the same or different macsec_sides.
 *
 * This function cannot be called concurrently with
 * bcm_plp_secy_channel_config_set or bcm_plp_secy_channel_config_get for the same
 * macsec_side. It can be called concurrently with other functions for the
 * same macsec_side or any function for a different macsec_side.
 *
 * @return BCM_PLP_SECY_STATUS_OK : success
 * @return BCM_PLP_SECY_ERROR_BAD_PARAMETER : incorrect input parameter
 * @return other values: device read/write errors.
 */

bcm_plp_secy_status_t bcm_plp_secy_channel_config_update(bcm_plp_sec_phy_access_t *pa1, bcm_plp_secy_channel_t * const channel_config_p);


/*! \brief bcm_plp_macsec_warmboot_register
 *
 * This function must be called prior to any other driver API function.
 * It registers the application-provided callback functions with the driver.
 * This function must be called both after a cold boot (hardware needs
 * to be configured) and after a warm boot (hardware is already configured).
 *
 * @param pa (input)
 *     bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 * @param bcm_ops (input)
 *     bcm_plp_macsec_warmboot_callbacks_t structure with the following callbacks.
 *     WarmBoot Alloc function callback.
 *     WarmBoot Free function callback. This is allowed to be NULL.
 *     Warmboot Write function callback.
 *     WarmBoot Read function callback.
 *
 * @return BCM_PLP_WARMBOOT_STATUS_OK : success
 * @return BCM_PLP_WARMBOOT_ERROR_BAD_PARAMETER : incorrect input parameter. Any of the function pointers other than Free_CB is NULL.
 * @return BCM_PLP_WARMBOOT_INTERNAL_ERROR : other failure
 */
bcm_plp_warmboot_status_t bcm_plp_macsec_warmboot_register(bcm_plp_sec_phy_access_t *pa, bcm_plp_macsec_warmboot_callbacks_t *bcm_ops);

/*! \brief bcm_plp_macsec_warmboot_shutdown
 *
 * This function can be called as the last driver function just prior
 * to a planned warm boot. For every storage area allocated by a
 * WarmBoot Alloc callback (and not yet freed by the WarmBoot_Free
 * callback) the application should make a call to WarmBoot Shutdown (the
 * order in which the calls are made is unspecified). No calls to other
 * driver API functions are allowed after calling this function.
 *
 * The implementation of this function in the Driver will typically free
 * any software resources belonging to the corresponding device, so the
 * system can be shut down in an orderly manner.
 * The implementation of this function in the Driver must not shut down
 * the corresponding hardware device.
 * The implementation of this function in the Driver must not free
 * the storage area allocated through the WarmBoot Alloc callback.
 *
 * @param pa (input)
 *     bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 * @param area_id (input)
 *     Area ID whose macsec resources the driver should shutdown.
 *
 * @return BCM_PLP_WARMBOOT_STATUS_OK : success
 * @return BCM_PLP_WARMBOOT_ERROR_BAD_PARAMETER : incorrect input parameter, area_id is not the ID of a valid storage area.
 * @return BCM_PLP_WARMBOOT_INTERNAL_ERROR : failure
 */
bcm_plp_warmboot_status_t bcm_plp_macsec_warmboot_shutdown(bcm_plp_sec_phy_access_t *pa, const unsigned int area_id);

/*! \brief bcm_plp_macsec_warmboot_restore
 *
 * This function must be called as the first function after
 * WarmBoot Register after a warm boot. For every storage area
 * allocated by a WarmBoot Alloc callback (and not yet freed by the
 * WarmBoot Free callback) the application must make a call to
 * WarmBoot Restore (the order in which the calls are made is
 * unspecified). The allocated storage areas remain valid after a warm
 * boot and after WarmBoot Restore returns.
 *
 * The implementation of this function in the Driver will typically
 * use the WarmBoot Read callback to read (part of) the contents of
 * the storage area and then call a device-specific restore function
 * to restore the state of the driver corresponding to the device
 * whose state was stored in this area.
 *
 * @param pa (input)
 *     bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 * @param area_id (input)
 *     Area ID whose macsec resources the driver should restore.
 *
 * @return BCM_PLP_WARMBOOT_STATUS_OK : success
 * @return BCM_PLP_WARMBOOT_ERROR_BAD_PARAMETER : incorrect input parameter, example, area_id is not the ID of a valid storage area.
 * @return BCM_PLP_WARMBOOT_INTERNAL_ERROR : failure
 */
bcm_plp_warmboot_status_t bcm_plp_macsec_warmboot_restore(bcm_plp_sec_phy_access_t *pa, const unsigned int area_id);

/*! \brief bcm_plp_macsec_warmboot_maxsize_get
 *
 * This function computes the maximum amount of storage that will be reserved
 * for each device using the WarmBoot API. If the application must reserve a
 * fixed size storage area before any callback functions can be used, it
 * can use this function.
 *
 * @param pa (input)
 *     bcm_plp_sec_phy_access_t structure pointer of the PHY device.
 * @param device_type (input)
 *     bcm_plp_macsec_warmboot_device_type_t device type.
 *
 * @param maxbyte_count_p (output)
 *     Maximum size of the storage area in bytes that will be reserved
 *     for this device type.
 *
 * @return BCM_PLP_WARMBOOT_STATUS_OK : success
 * @return BCM_PLP_WARMBOOT_ERROR_BAD_PARAMETER : incorrect input parameter, example, any pointer is NULL.
 */
bcm_plp_warmboot_status_t bcm_plp_macsec_warmboot_maxsize_get(bcm_plp_sec_phy_access_t *pa, const bcm_plp_macsec_warmboot_device_type_t device_type, unsigned int * const maxbyte_count_p);

/*! \brief Enable or Disable Port macro time sync 
 *
 *	This API is used enable One Step or Two step pipeline processing in port macro
 *	time sync.
 *
 *  @param mac_info  Represents MAC access\n
 *  @param flags     Represents One step or two step process pipeline\n
 *                   0x1 : Enable Rx 
 *                   0x4 : Enable One Step processing\n
 *                   ex: To enable One step with Rx, user can pass flags as 0x5
 *  @param enable    Enable/disable TS\n
 *                   0 : Disable
 *                   1 : Enable
 *
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_pm_timesync_enable_set(bcm_plp_mac_access_t mac_info, unsigned int flags, unsigned int enable);

/*! \brief Get Enabled status of port macro time sync 
 *
 *	This API is used get the enabled status of One Step or Two step pipeline processing 
 *	in port macro time sync.
 *
 *  @param mac_info  Represents MAC access\n
 *  @param flags     Represents One step or two step process pipeline\n
 *                   0x4 : Get enabled status of One Step processing\n
 *  @param enable    output, Enable/disable status of TS\n
 *                   0 : Disable
 *                   1 : Enable
 *
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_pm_timesync_enable_get(bcm_plp_mac_access_t mac_info, unsigned int flags, unsigned int *enable);

/*! \brief Get time sync Tx information
 *
 *	This API is used get the tx SOP information  of port macro time sync.
 *
 *  @param mac_info  Represents MAC access\n
 *  @param ts_tx_info    Output, Tx information\n
 *                       ts_in_fifo_lo : Lower 32bit of Timestamp in Fifo \n
 *                       ts_in_fifo_hi : Higher 32bit of Timestamp in Fifo \n
 *                       ts_seq_id     : Sequence id of tx 1588 packet\n
 *                       ts_sub_nanosec: Sub nanoseconds of tx 1588 packet \n
 *
 *	@return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_pm_timesync_tx_info_get(bcm_plp_mac_access_t mac_info, bcm_plp_pm_ts_tx_info_t* ts_tx_info);

/*! \brief MAC MIB Statistics get
 *
 *  This API is used to get MAC MIB statistics
 *  @param mac_info  Represents MAC access\n
 *  @param stat_type input, Represents the type of MIB counter\n
 *  @param count  out, counter value  \n
 *
 *  @return BCM_PM_IF_SUCCESS(0) for success and corresponding error code on failure
 */
int bcm_plp_mac_mib_stat_get(bcm_plp_mac_access_t mac_info, bcm_plp_mib_stat_type_t stat_type, unsigned long *count);

