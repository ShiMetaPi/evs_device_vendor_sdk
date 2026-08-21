#include "../vp_sensors.h"

#define SENSOR_WIDTH  1920
#define SENSOR_HEIGHT  1080
#define SENSOE_FPS 30
#define RAW10 0x2B

static mipi_config_t sc230ai_mipi_config = {
	.rx_enable = 1,
	.rx_attr = {
		.phy = 0,
		.lane = 1,
		.datatype = RAW10,
		.fps = SENSOE_FPS,
		.mclk = 24,
		.mipiclk = 810,
		.width = SENSOR_WIDTH,
		.height = SENSOR_HEIGHT,
		.linelenth = 2149,
		.framelenth = 1125 * 2,
		.settle = 22,
		.channel_num = 1,
		.channel_sel = {0},
	},

	.end_flag = MIPI_CONFIG_END_FLAG,
};

static camera_config_t sc230ai_camera_config = {
		/* 0 */
		.name = "sc230ai",
		.addr = 0x30,
		.eeprom_addr = 0x51,
		.serial_addr = 0x40,
		.sensor_mode = 6,
		.fps = SENSOE_FPS,
		.width = SENSOR_WIDTH,
		.height = SENSOR_HEIGHT,
		.format = RAW10,
		.extra_mode = 0,
		.config_index = 0,
		.mipi_cfg = &sc230ai_mipi_config, // MIPI配置,NULL自动获取
		// .gpio_enable = 0x07,
		// .gpio_level = 0x00,
		.calib_lname = "lib_sc230ai_linear.so",
		.end_flag = CAMERA_CONFIG_END_FLAG,
};

static isp_attr_t sc230ai_isp_attr = {
	.channel = {
		.hw_id = 1,
		.slot_id = 4,
		.ctx_id = -1, //#define AUTO_ALLOC_ID -1
	},
	.work_mode = 0,
	.hdr_mode = 1,
	.size = {
		.width = SENSOR_WIDTH,
		.height = SENSOR_HEIGHT,
	},
	.frame_rate = 30,
	.sched_mode = 1,
	.algo_state = 1,
	.isp_combine = {
		.isp_channel_mode = 0, //ISP_CHANNEL_MODE_NORMAL
		.bind_channel = {
			.bind_hw_id = 0,
			.bind_slot_id = 0,
		},
	},
	.clear_record = 0, //json和代码中未拿到，设置为0
	.isp_sw_ctrl = {
		.ae_stat_buf_en = 1,
		.awb_stat_buf_en = 1,
		.ae5bin_stat_buf_en = 1,
		.ctx_buf_en = 0,
		.pixel_consistency_en = 0,
	},
};

static isp_ichn_attr_t sc230ai_isp_ichn_attr = {
	.input_crop_cfg = {
		.enable = 0,
		.rect = {
			.x = 0,
			.y = 0,
			.width = 0,
			.height = 0,
		},
	},
	.in_buf_noclean = 1,
	.in_buf_noncached = 0,
};

static isp_ochn_attr_t sc230ai_isp_ochn_attr = {
	.output_crop_cfg = {
		.enable = 0,
		.rect = {
			.x = 0,
			.y = 0,
			.width = 0,
			.height = 0,
		},
	},
	.out_buf_noinvalid = 1,
	.out_buf_noncached = 0,
	.output_raw_level = 0, //ISP_OUTPUT_RAW_LEVEL_SENSOR_DATA
	.stream_output_mode = 1, //convert_isp_stream_output(1),
	.axi_output_mode = 9, //convert_isp_axi_output(0),
	.buf_num = 3,
};

static vin_node_attr_t sc230ai_vin_node_attr = {
	.vcon_attr = {
		.bus_main = 2,
		.bus_second = 2,
	},

	.cim_attr = {
		.mipi_en = 1,
		.cim_isp_flyby = 0,
		.cim_pym_flyby = 0,
		.mipi_rx = 0,
		.vc_index = 0,
		.ipi_channels = 1,
		.y_uv_swap = 0, //(uint32_t)vpf_get_json_value(p_node_mipi, "y_uv_swap");
		.func = {
			.enable_frame_id = 1,
			.set_init_frame_id = 1,
			.enable_pattern = 0,
			.lpwm_trig_sel = (int32_t)LPWM_CHN_INVALID,
			.skip_frame = 2, //0: disable, 1: soft skip frame, 2: drop frist few frame
			.skip_nums = 1, //drop frist frame
		},
		.rdma_input = {
			.rdma_en = 0,
			.stride = 0,
			.pack_mode = 1,
			.buff_num = 6,
		},
	},
	.lpwm_attr = {
		.lpwm_chn_attr = {
			{	.enable = 1,
				.trigger_source = 0,
				.trigger_mode = 1,
				.period = 33333,
				.offset = 10,
				.duty_time = 100,
				.threshold = 0,
				.adjust_step = 0,
			},
			{	.enable = 1,
				.trigger_source = 0,
				.trigger_mode = 1,
				.period = 33333,
				.offset = 10,
				.duty_time = 100,
				.threshold = 0,
				.adjust_step = 0,
			},
			{	.enable = 1,
				.trigger_source = 0,
				.trigger_mode = 1,
				.period = 33333,
				.offset = 10,
				.duty_time = 100,
				.threshold = 0,
				.adjust_step = 0,
			},
			{	.enable = 1,
				.trigger_source = 0,
				.trigger_mode = 1,
				.period = 33333,
				.offset = 10,
				.duty_time = 100,
				.threshold = 0,
				.adjust_step = 0,
			},
		},
	},
};

static vin_ichn_attr_t sc230ai_vin_ichn_attr = {
	.width =  SENSOR_WIDTH,
	.height = SENSOR_HEIGHT,
	.format = RAW10,
};

static vin_attr_ex_t sc230ai_vin_attr_ex = {
	.cim_static_attr = {
		.water_level_mark = 0,
	},
};

static vin_ochn_attr_t sc230ai_vin_ochn_attr = {
	.ddr_en = 1,
	.vin_basic_attr = {
		.format = RAW10,
		.wstride = 0,
		.pack_mode = 1,
	},
	.pingpong_ring = 1,
	.roi_en = 0,
	.roi_attr = {
		.roi_x = 1280,
		.roi_y = 720,
		.roi_width = 64,
		.roi_height = 64,
	},
	.rawds_en = 0,
	.rawds_attr = {
		.rawds_mode = 0,
	},
};

static struct ynr_init_attr sc230ai_ynr_attr = {
	.work_mode = 1,
	.slot_id = 4,

	.width = SENSOR_WIDTH,
	.height = SENSOR_HEIGHT,
	.nr_static_switch = 0b01, // (nr3d_en << 1) | (nr2d_en);
	.in_stride = {
		SENSOR_WIDTH, SENSOR_HEIGHT
	},
	.nr2d_en = 1,
	.nr3d_en = 0,

	.dma_output_en = 0, // nr3d_en

	.debug_en = 0,
};

static pym_cfg_t sc230ai_pym_config = {
	.hw_id = 1,
	.pym_mode = 1,
	.slot_id = 4,
	.axi_burst_len = 0,
	.in_linebuff_watermark = 0,
	.out_buf_noinvalid = 1,
	.out_buf_noncached = 0,
	.in_buf_noclean = 1,
	.in_buf_noncached = 0,
	.buf_consecutive = 0,
	.pingpong_ring = 0,
	.output_buf_num = 6,
	.timeout = 0,
	.threshold_time = 0,
	.layer_num_trans_next = 0,
	.layer_num_share_prev = -1,
	.chn_ctrl = {
		.pixel_num_before_sol = 2,
		.invalid_head_lines = 0,
		.src_in_width = SENSOR_WIDTH,
		.src_in_height = SENSOR_HEIGHT,
		.src_in_stride_y = SENSOR_WIDTH,
		.src_in_stride_uv = SENSOR_WIDTH,
		.suffix_hb_val = 100,
		.prefix_hb_val = 2,
		.suffix_vb_val = 10,
		.prefix_vb_val = 0,
		.bl_max_layer_en = 5,
		.ds_roi_en = 1,
		.ds_roi_uv_bypass = 0,
		//.ds_roi_sel = "\000\000\000\000\000",
		//.ds_roi_layer = "\000\000\000\000\000",
		.ds_roi_info = {
			[0] = {
				.start_top = 0,
				.start_left = 0,
				.region_width = SENSOR_WIDTH,
				.region_height = SENSOR_HEIGHT,
				.wstride_uv = SENSOR_WIDTH,
				.wstride_y = SENSOR_WIDTH,
				.vstride = SENSOR_HEIGHT,
				.step_v = 0,
				.step_h = 0,
				.out_width = SENSOR_WIDTH,
				.out_height = SENSOR_HEIGHT,
				.phase_y_v = 0,
				.phase_y_h = 0,
			},
		},
	},

	.fb_buf_num = 2,
	.magicNumber = 0x12345678,
};

vp_sensor_config_t sc230ai_linear_1920x1080_raw10_30fps_1lane = {
	.chip_id_reg = 0x3107,
	.chip_id = 0xcb34,
	.sensor_i2c_addr_list = {0x30,0x32},
	.sensor_name = "sc230ai-30fps",
	.config_file = "linear_1920x1080_raw10_30fps_1lane.c",
	.camera_config = &sc230ai_camera_config,
	// .deserial_config = NULL,
	.vin_ichn_attr = &sc230ai_vin_ichn_attr,
	.vin_node_attr = &sc230ai_vin_node_attr,
	.vin_attr_ex = &sc230ai_vin_attr_ex,
	.vin_ochn_attr = &sc230ai_vin_ochn_attr,

	.isp_attr      = &sc230ai_isp_attr,
	.isp_ichn_attr = &sc230ai_isp_ichn_attr,
	.isp_ochn_attr = &sc230ai_isp_ochn_attr,
	.ynr_attr = &sc230ai_ynr_attr,
	.pym_config = &sc230ai_pym_config,
};
