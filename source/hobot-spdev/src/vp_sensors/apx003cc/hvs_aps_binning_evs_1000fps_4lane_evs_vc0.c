#include "vp_sensors.h"

#define APS_WIDTH  1632
#define APS_HEIGHT 1224
#define EVS_WIDTH  4096
#define EVS_HEIGHT 1024

#define APS_FPS    30
#define EVS_FPS    30

#define APS_FORMAT 0x12b
#define RAW10      0x12b
#define EVS_FORMAT 0x12a

static mipi_config_t apx003cc_mipi_config = {
	.rx_enable = 1,
	.rx_attr = {
		.phy = 0,
		.lane = 4,
		.datatype = 0x12a,
		.fps = 30,
		.mclk = 1,
		.mipiclk = 10000,
		.width = EVS_WIDTH,
		.height = EVS_HEIGHT,
		.linelenth = 4160,		//0x41a*4
		.framelenth = 2582,		//0x0c66
		.settle = 10,
		.channel_num = 2,
		.channel_sel = {0,1},
	},

    .rx_ex_mask = 0x40|(1<<22)|(1<<23),
	.rx_attr_ex = {
		.stop_check_instart = 1,
		.ipi1_dt = 0x12a,
		.ipi2_dt = 0x12b,
	},
	.end_flag = MIPI_CONFIG_END_FLAG,
};

static camera_config_t apx003cc_camera_config = {
	.name = "apx003cc",
	.addr = 0x3c,
	.eeprom_addr = 0x51,
	.serial_addr = 0x40,
	.sensor_mode = 2,
	.fps = EVS_FPS,
	.width = EVS_WIDTH,
	.height = EVS_HEIGHT,
	.format = EVS_FORMAT,
	.extra_mode = 0,
	.config_index = 1000,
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
		.width = EVS_WIDTH,
		.height = EVS_HEIGHT,
	},
	.frame_rate = 30,
	.sched_mode = 1,
	.algo_state = 1,
	.isp_combine = {
		.isp_channel_mode = 0,
		.bind_channel = {
			.bind_hw_id = 0,
			.bind_slot_id = 1,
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
		.mipi_rx = 1,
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
	.width = EVS_WIDTH,
	.height = EVS_HEIGHT,
	.format = 42,
};

static vin_attr_ex_t apx003cc_vin_attr_ex = {
	.cim_static_attr = {
		.water_level_mark = 0,
	},
};

static vin_ochn_attr_t apx003cc_vin_ochn_attr = {
	.ddr_en = 1,
	.vin_basic_attr = {
		.format = 42,
		.wstride = 0,
		.pack_mode = 1,
	},
	.pingpong_ring = 1,
	.roi_en = 0,
	.roi_attr = {
		.roi_x = EVS_WIDTH,
		.roi_y = EVS_HEIGHT,
		.roi_width = 64,
		.roi_height = 64,
	},
	.rawds_en = 0,
	.rawds_attr = {
		.rawds_mode = 0,
	},
};

vp_sensor_config_t apx003cc_hvs_evs_4096x1024_raw8_1000fps_4lane = {
	.chip_id_reg = 0x3428,
	.chip_id = 0x0808,
	.sensor_i2c_addr_list = {0x3c},
	.sensor_type = SENSOR_TYPE_NORMAL,
	.sensor_name = "apx003cc-hvs-evs-4096x1024-raw8-1000fps-4lane-vc0",
	.config_file = "hvs_aps_binning_evs_1000fps_4lane_evs_vc0.c",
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
