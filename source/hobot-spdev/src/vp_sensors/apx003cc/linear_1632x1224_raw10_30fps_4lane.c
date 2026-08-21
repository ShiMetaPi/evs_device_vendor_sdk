#include "vp_sensors.h"

#define SENSOR_WIDTH  1632
#define SENSOR_HEIGHT  1224

static mipi_config_t apx003cc_mipi_config = {
	.rx_enable = 1,
	.rx_attr = {
		.phy = 0,
		.lane = 4,
		.datatype = 0x12b,
		.fps = 30,
		.mclk = 24,
		.mipiclk = 4000,
		.width = 1632,
		.height = 1224,
		.linelenth = 4200,		//0x41a*4
		.framelenth = 3174,		//0x0c66
		.settle = 10,
		.channel_num = 1,
		.channel_sel = {0},
	},

	.rx_ex_mask = 0x40,
	.rx_attr_ex = {
		.stop_check_instart = 1,
	},
	.end_flag = MIPI_CONFIG_END_FLAG,
};

static camera_config_t apx003cc_camera_config = {
	.name = "apx003cc",
	.addr = 0x3c,
	.eeprom_addr = 0x51,
	.serial_addr = 0x40,
	.sensor_mode = 1,
	.fps = 30,
	.width = 1632,
	.height = 1224,
	.format = 0x12b,
	.extra_mode = 0,
	.config_index = 0,
	.mipi_cfg = &apx003cc_mipi_config,
	.end_flag = CAMERA_CONFIG_END_FLAG,
	.calib_lname = "lib_imx219_linear.so",
};



static isp_attr_t apx003cc_isp_attr = {
	.channel = {
		.hw_id = 1,
		.slot_id = 4,
		.ctx_id = -1,
	},
	.work_mode = 0,
	.hdr_mode = 1,
	.size = {
		.width = 1632,
		.height = 1224,
	},
	.frame_rate = 30,
	.sched_mode = 1,
	.algo_state = 1,
	.isp_combine = {
		.isp_channel_mode = 0,
		.bind_channel = {
			.bind_hw_id = 0,
			.bind_slot_id = 0,
		},
	},
	.clear_record = 0,
	.isp_sw_ctrl = {
		.ae_stat_buf_en = 1,
		.awb_stat_buf_en = 1,
		.ae5bin_stat_buf_en = 1,
		.ctx_buf_en = 0,
		.pixel_consistency_en = 0,
	},
};

static isp_ichn_attr_t apx003cc_isp_ichn_attr = {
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

static isp_ochn_attr_t apx003cc_isp_ochn_attr = {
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
	.output_raw_level = 0,
	.stream_output_mode = 1,
	.axi_output_mode = 9,
	.buf_num = 3,
};

static vin_node_attr_t apx003cc_vin_node_attr = {
	.vcon_attr = {
		.bus_main = 2,
		.bus_second = 2,
	},

	.cim_attr = {
		.mipi_en = 1,
		.cim_isp_flyby = 1,
		// .cim_pym_flyby = 0,
		.mipi_rx = 0,
		.vc_index = 0,
		.ipi_channels = 1,
		// .y_uv_swap = 0,
		.func = {
			.enable_frame_id = 1,
			.set_init_frame_id = 1,
			.enable_pattern = 0,
			.lpwm_trig_sel = (int32_t)LPWM_CHN_INVALID,
		},
		.rdma_input = {
			.rdma_en = 0,
			.stride = 0,
			.pack_mode = 1,
			.buff_num = 6,
		},
	},
};

static vin_ichn_attr_t apx003cc_vin_ichn_attr = {
	.width = 1632,
	.height = 1224,
	.format = 43,
};

static vin_attr_ex_t apx003cc_vin_attr_ex = {
	.cim_static_attr = {
		.water_level_mark = 0,
	},
};

static vin_ochn_attr_t apx003cc_vin_ochn_attr = {
	.ddr_en = 1,
	.vin_basic_attr = {
		.format = 43,
		.wstride = 0,
		.pack_mode = 1,
	},
	.pingpong_ring = 1,
	.roi_en = 0,
	.roi_attr = {
		.roi_x = 1632,
		.roi_y = 1224,
		.roi_width = 64,
		.roi_height = 64,
	},
	.rawds_en = 0,
	.rawds_attr = {
		.rawds_mode = 0,
	},
};

vp_sensor_config_t apx003cc_linear_1632x1224_raw10_30fps_4lane = {
	.chip_id_reg = 0x3428,
	.chip_id = 0x0808,
	.sensor_i2c_addr_list = {0x3c},
	.sensor_type = SENSOR_TYPE_NORMAL,
	.sensor_name = "apx003cc-1632x1224-30fps-4lane",
	.config_file = "linear_1632x1224_raw10_30fps_4lane.c",
	.camera_config = &apx003cc_camera_config,
	.deserial_node_attr = NULL,
	.vin_ichn_attr = &apx003cc_vin_ichn_attr,
	.vin_node_attr = &apx003cc_vin_node_attr,
	.vin_attr_ex   = &apx003cc_vin_attr_ex,
	.vin_ochn_attr = &apx003cc_vin_ochn_attr,
	.isp_attr      = &apx003cc_isp_attr,
	.isp_ichn_attr = &apx003cc_isp_ichn_attr,
	.isp_ochn_attr = &apx003cc_isp_ochn_attr,
};
