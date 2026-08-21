// Copyright (c) 2024，D-Robotics.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "vp_sensors.h"

#define APS_WIDTH  1632
#define APS_HEIGHT 1224
#define EVS_WIDTH  4096
#define EVS_HEIGHT 1024

#define APS_FPS    30
#define EVS_FPS    30

#define APS_FORMAT 0x2B
#define RAW10      0x2B
#define EVS_FORMAT 0x2A

static mipi_config_t apx003cc_mipi_config = {
	.rx_enable = 1,
	.rx_attr = {
		.phy = 0,
		.lane = 4,
		.datatype = EVS_FORMAT,
		.fps = EVS_FPS,
		.mclk = 24,
		.mipiclk = 10000,
		.width = EVS_WIDTH,
		.height = EVS_HEIGHT,
		.linelenth = 4160,		
		.framelenth = 2582,		
		.settle = 30,
		.channel_num = 2,
		.channel_sel = {0,1},
	},
	.rx_ex_mask = 0x40|(1<<22)|(1<<23),
	.rx_attr_ex = {
		.stop_check_instart = 1,
		.ipi1_dt = 0x2a,
		.ipi2_dt = 0x2b,
	},
};

static camera_config_t apx003cc_camera_config = {
	.name = "apx003cc",
	.addr = 0x3c,
	.sensor_mode = 2,
	.fps = EVS_FPS,
	.config_index = 1000,
	.format = RAW10,
	.width = EVS_WIDTH,
	.height = EVS_HEIGHT,
	.gpio_enable_bit = 0x01,
	.gpio_level_bit = 0x00,
	.mipi_cfg = &apx003cc_mipi_config,
	.calib_lname = "/usr/hobot/bin/apx003cc_1632x1232_tuning.json",
};

static vin_node_attr_t apx003cc_vin_node_attr = {
	.cim_attr = {
		.mipi_rx = 0,
		.vc_index = 0,
		.ipi_channel = 1,
		.cim_isp_flyby = 1,
		.func = {
			.enable_frame_id = 1,
			.set_init_frame_id = 0,
			.hdr_mode = NOT_HDR,
			.time_stamp_en = 0,
		},

	},
};

static vin_attr_ex_t vin_attr_ex = {
	.vin_attr_ex_mask = 0x80,
	.mclk_ex_attr = {
		.mclk_freq = 24000000,
	},
};

static vin_ichn_attr_t apx003cc_vin_ichn_attr = {
	.width = EVS_WIDTH,
	.height = EVS_HEIGHT,
	.format = EVS_FORMAT,
};

static vin_ochn_attr_t apx003cc_vin_ochn_attr = {
	.ddr_en = 1,
	.ochn_attr_type = VIN_BASIC_ATTR,
	.vin_basic_attr = {
		.format = EVS_FORMAT,
		// 硬件 stride 跟格式匹配，通过行像素根据raw数据bit位数计算得来
		// 8bit：x1, 10bit: x2 12bit: x2 16bit: x2,例raw10，1920 x 2 = 3840
		.wstride = (EVS_WIDTH) * 1,
	},
};

static isp_attr_t apx003cc_isp_attr = {
	.input_mode = 2, // 0: online, 1: mcm, 类似offline
	.sensor_mode= ISP_NORMAL_M,
	.crop = {
		.x = 0,
		.y = 0,
		.h = EVS_HEIGHT,
		.w = EVS_WIDTH,
	},
};

static isp_ichn_attr_t apx003cc_isp_ichn_attr = {
	.width = EVS_WIDTH,
	.height = EVS_HEIGHT,
	.fmt = FRM_FMT_RAW,
	.bit_width = 10,
};

static isp_ochn_attr_t apx003cc_isp_ochn_attr = {
	.ddr_en = 1,
	.fmt = FRM_FMT_NV12,
	.bit_width = 8,
};

vp_sensor_config_t apx003cc_hvs_evs_4096x1024_raw8_1000fps_4lane = {
	.chip_id_reg = 0x3428,
	.chip_id = 0x0808,
	.sensor_i2c_addr_list = {0x3c},
	.sensor_name = "apx003cc-hvs-evs-4096x1024-raw8-1000fps-4lane-vc0",
	.config_file = "hvs_aps_binning_evs_1000fps_4lane_evs_vc0.c",
	.camera_config = &apx003cc_camera_config,
	.vin_ichn_attr = &apx003cc_vin_ichn_attr,
	.vin_node_attr = &apx003cc_vin_node_attr,
	.vin_attr_ex   = &vin_attr_ex,
	.vin_ochn_attr = &apx003cc_vin_ochn_attr,
	.isp_attr      = &apx003cc_isp_attr,
	.isp_ichn_attr = &apx003cc_isp_ichn_attr,
	.isp_ochn_attr = &apx003cc_isp_ochn_attr,
};
