//
// Copyright 2021 Rockchip Electronics S.LSI Co. LTD
//
// Licensed under the Apache License, Version 2.0 (the "License") noexcept;
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//      http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
//

#ifndef BASEPARAMETER_API_H_
#define BASEPARAMETER_API_H_

#include <fcntl.h>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cerrno>
#include <string>
#include <unistd.h>
#include <cutils/log.h>
#include <cutils/properties.h>
#include <xf86drm.h>
#include <xf86drmMode.h>
#include <pthread.h>

//namespace android {
// PRQA S 1051,2300 ++

using u8  = unsigned char;
using s8  = char;
using u16 = unsigned short;
using s16 = signed short;
using u32 = unsigned int;
using s32 = signed int;

constexpr u8 BASEPARAMETER_MAJOR_VERSION { 2U };
constexpr u8 BASEPARAMETER_MINOR_VERSION { 1U };
constexpr u32 AUTO_BIT_RESET { 0x00U };
constexpr u32 RESOLUTION_AUTO { (1U<<0) };
constexpr u32 COLOR_AUTO { (1U<<1) };
constexpr u32 HDCP1X_EN { (1U<<2) };
constexpr u32 RESOLUTION_WHITE_EN { (1U<<3) };
constexpr u8 DEFAULT_BRIGHTNESS { 50U };
constexpr u8 DEFAULT_CONTRAST { 50U };
constexpr u8 DEFAULT_SATURATION { 50U };
constexpr u8 DEFAULT_HUE { 50U };
constexpr u8 BASE_PARAMETER { 0U };
constexpr u8 BACKUP_PARAMETER { 1U };

enum output_format : u32 {
    output_rgb=0,
    output_ycbcr444=1,
    output_ycbcr422=2,
    output_ycbcr420=3,
    output_ycbcr_high_subsampling=4,  // (YCbCr444 > YCbCr422 > YCbCr420 > RGB)
    output_ycbcr_low_subsampling=5, // (RGB > YCbCr420 > YCbCr422 > YCbCr444)
    invalid_output=6,
};

enum output_depth : u32 {
    Automatic=0,
    depth_24bit=8,
    depth_30bit=10,
};

enum csc_mode : u32 {
    HIGH_QUALITY_MODE=0,
    LOW_LATENCY_MODE=1,
};

struct disp_header {
    u32 connector_type; // 显示设备connector type
    u32 connector_id; // 显示设备connector id
    u32 offset; // disp_info偏移
};

struct drm_display_mode {
    // Proposed mode values
    s32 clock; // in kHz 
    s32 hdisplay;
    s32 hsync_start;
    s32 hsync_end;
    s32 htotal;
    s32 vdisplay;
    s32 vsync_start;
    s32 vsync_end;
    s32 vtotal;
    s32 vrefresh;
    s32 vscan;
    u32 flags;
    s32 picture_aspect_ratio;
};

struct screen_info {
    u32 type; // connector 类型， 4 bytes
    u32 id; // 4 byte, 用于区别相同 type 的不同设备
    struct drm_display_mode resolution; // 52 bytes
    enum output_format  format;  // 4 bytes
    enum output_depth depthc; // 4 bytes
    u32 feature; // 4 bytes
};

struct bcsh_info {
    u16 brightness;
    u16 contrast;
    u16 saturation;
    u16 hue;
};

struct overscan_info {
    u32 maxvalue;
    u16 leftscale;
    u16 rightscale;
    u16 topscale;
    u16 bottomscale;
};

struct gamma_lut_data{
    u16 size;
    u16 lred[1024];
    u16 lgreen[1024];
    u16 lblue[1024];
};

struct cubic_lut_data{
    u16 size;
    u16 lred[4913];
    u16 lgreen[4913];
    u16 lblue[4913];
};

struct framebuffer_info {
    u32 framebuffer_width;
    u32 framebuffer_height;
    u32 fps;
};

struct disp_info {
    s8 disp_head_flag[6]; // disp 头标识，"DISP_N", N 可以是0-7, size: 6 Byte
    struct screen_info screen_info[4]; // 支持热插拔的设备接不同的设备，如DP出来可能接 DP->HDMI 或者 DP->VGA, size: 72 * 4 = 288 Byte
    struct bcsh_info bcsh_info; // 调节亮度、对比度、饱和度、色度信息, size: 8 Byte
    struct overscan_info overscan_info; // 过扫描信息, size: 16 Byte
    struct gamma_lut_data gamma_lut_data; // gamma 信息, size: 6146 Byte
    struct cubic_lut_data cubic_lut_data; // 3D lut信息, size: 29480 Byte
    struct framebuffer_info framebuffer_info; // framebuffer信息, size: 12 Byte
    u32 reserved[244]; // 预留, size: 976 Byte
    u32 crc; // CRC 校验, size: 4 Byte
};

struct csc_info {
    bool cscEnable;
    csc_mode mode;
    u32 cscBrightness;
    u32 cscContrast;
    u32 cscSaturation;
    u32 cscHue;
    u32 cscRGain;
    u32 cscGGain;
    u32 cscBGain;
};

struct dci_info {
    bool dciEnable;
    u16 dciWgtCoef_low[33];
    u16 dciWgtCoef_mid[33];
    u16 dciWgtCoef_high[33];
    u16 dciWeight_low[32];
    u16 dciWeight_mid[32];
    u16 dciWeight_high[32];
};

struct acm_info {
    bool acmEnable;
    s16 acmTableDeltaYbyH[65];
    s16 acmTableDeltaHbyH[65];
    s16 acmTableDeltaSbyH[65];
    s16 acmTableGainYbyY[585];
    s16 acmTableGainHbyY[585];
    s16 acmTableGainSbyY[585];
    s16 acmTableGainYbyS[845];
    s16 acmTableGainHbyS[845];
    s16 acmTableGainSbyS[845];
    u32 lumGain;
    u32 hueGain;
    u32 satGain;
};

struct pq_tuning_info {
    struct csc_info csc;
    struct dci_info dci;
    struct acm_info acm;
    struct gamma_lut_data gamma;
    u32 crc;
};

struct white_balance_info {
    u32 rgain;
    u32 ggain;
    u32 bgain;
};

struct pq_factory_info {
    struct bcsh_info bcsh[4];
    struct white_balance_info white_balance[4];
    u8 cur_bcsh_index;
    u8 cur_white_balance_index;
    u8 cur_dci_index;
    u8 cur_acm_index;
    u8 cur_gamma_index;
    u8 cur_cubic_index;
    u32 crc;
};

struct pq_sharp_info {
    bool sharpEnable;
    u32 sharpPeakingGain;
    bool sharpEnableShootCtrl;
    u32 sharpShootCtrlOver;
    u32 sharpShootCtrlUnder;
    bool sharpEnableCoringCtrl;
    u16 sharpCoringCtrlRatio[4];
    u16 sharpCoringCtrlZero[4];
    u16 sharpCoringCtrlThrd[4];
    bool sharpEnableGainCtrl;
    u16 sharpGainCtrlPos[4];
    bool sharpEnableLimitCtrl;
    u16 sharpLimitCtrlPos0[4];
    u16 sharpLimitCtrlPos1[4];
    u16 sharpLimitCtrlBndPos[4];
    u16 sharpLimitCtrlRatio[4];
    u8 cur_sharp_index;
    u32 sharpPeakingGainMode[4];
    u8 cur_sharp_peaking_gain_mode_index;
    u32 crc;
};

struct aipq_info {
    bool aiSDEnable;
    bool aiSREnable;
    u32 aiSRFixModelIdx;
    bool aiSRTuningEnable;
    u32 aiSRUsmGainNatural;
    bool aiSRUsmEnableCtrlNatural;
    u32 aiSRUsmCtrlOverNatural;
    u32 aiSRUsmCtrlUnderNatural;
    u32 aiSRFusionGainNatural;
    bool aiSRFusionEnableCtrlNatural;
    u32 aiSRFusionCtrlOverNatural;
    u32 aiSRFusionCtrlUnderNatural;
    u32 aiSRUsmGainTextual;
    bool aiSRUsmEnableCtrlTextual;
    u32 aiSRUsmCtrlOverTextual;
    u32 aiSRUsmCtrlUnderTextual;
    u32 aiSRFusionGainTextual;
    bool aiSRFusionEnableCtrlTextual;
    u32 aiSRFusionCtrlOverTextual;
    u32 aiSRFusionCtrlUnderTextual;
    u32 crc;
};

struct baseparameter_info {
    s8 head_flag[4]; /* 头标识， "BASP" */
    u16 major_version; /* Baseparameter 大版本信息 */
    u16 minor_version; /* Baseparameter 小版本信息 */
    struct disp_header disp_header[8]; /* 通过head可以正确找到每一个显示设备的偏移,按现在每个disp_info的大小，最多支持8个disp */
    struct disp_info disp_info[8]; /* 显示设备信息 */
    struct pq_tuning_info pq_tuning_info; /*PQ tuning数据 */
    struct pq_factory_info pq_factory_info;	/*工厂存储的PQ数据 */
    struct pq_sharp_info pq_sharp_info;	/*PQ sharp数据 */
    struct aipq_info aipq_info;	/*AI PQ数据 */
};

constexpr s8 const *const device_template[] =
{
    "/dev/block/platform/1021c000.dwmmc/by-name/baseparameter",
    "/dev/block/platform/30020000.dwmmc/by-name/baseparameter",
    "/dev/block/platform/fe330000.sdhci/by-name/baseparameter",
    "/dev/block/platform/ff520000.dwmmc/by-name/baseparameter",
    "/dev/block/platform/ff0f0000.dwmmc/by-name/baseparameter",
    "/dev/block/platform/30030000.nandc/by-name/baseparameter",
    "/dev/block/rknand_baseparameter",
    "/dev/block/by-name/baseparameter",
    nullptr
};

class baseparameter_api {
public:
    baseparameter_api() noexcept;
    baseparameter_api(baseparameter_api const&) = delete;
    baseparameter_api& operator=(baseparameter_api const&) = delete;
    baseparameter_api( baseparameter_api&&) = delete;
    baseparameter_api& operator=(baseparameter_api&&) = delete;
    ~baseparameter_api() noexcept;
    static bool have_baseparameter() noexcept;
    static s32 dump_baseparameter(s8 const* const file_path) noexcept;
    static s32 get_disp_info(u32 const connector_type, u32 const connector_id, struct disp_info* const info) noexcept;
    static s32 set_disp_info(u32 const connector_type, u32 const connector_id, struct disp_info* const info) noexcept;
    static s32 get_screen_info(u32 const connector_type, u32 const connector_id, s32 const index, struct screen_info* const info) noexcept;
    static s32 set_screen_info(u32 const connector_type, u32 const connector_id, s32 const index, struct screen_info const* const info) noexcept;
    static u16 get_brightness(u32 const connector_type, u32 const connector_id) noexcept;
    static u16 get_contrast(u32 const connector_type, u32 const connector_id) noexcept;
    static u16 get_saturation(u32 const connector_type, u32 const connector_id) noexcept;
    static u16 get_hue(u32 const connector_type, u32 const connector_id) noexcept;
    static s32 set_brightness(u32 const connector_type, u32 const connector_id, u16 const value) noexcept;
    static s32 set_contrast(u32 const connector_type, u32 const connector_id, u16 const value) noexcept;
    static s32 set_saturation(u32 const connector_type, u32 const connector_id, u16 const value) noexcept;
    static s32 set_hue(u32 const connector_type, u32 const connector_id, u16 const value) noexcept;
    static s32 get_overscan_info(u32 const connector_type, u32 const connector_id, struct overscan_info* const info) noexcept;
    static s32 set_overscan_info(u32 const connector_type, u32 const connector_id, struct overscan_info const* const info) noexcept;
    static s32 get_gamma_lut_data(u32 const connector_type, u32 const connector_id, struct gamma_lut_data* const data) noexcept;
    static s32 set_gamma_lut_data(u32 const connector_type, u32 const connector_id, struct gamma_lut_data const* const data) noexcept;
    static s32 get_cubic_lut_data(u32 const connector_type, u32 const connector_id, struct cubic_lut_data* const data) noexcept;
    static s32 set_cubic_lut_data(u32 const connector_type, u32 const connector_id, struct cubic_lut_data const* const data) noexcept;
    static s32 set_disp_header(u32 const index, u32 const connector_type, u32 const connector_id) noexcept;
    static s32 get_all_disp_header(struct disp_header* const headers) noexcept;
    static bool validate() noexcept;
    static s32 get_framebuffer_info(u32 const connector_type, u32 const connector_id, framebuffer_info* const info) noexcept;
    static s32 set_framebuffer_info(u32 const connector_type, u32 const connector_id, framebuffer_info const* const info) noexcept;
    static s32 get_baseparameter_info(u32 const index, baseparameter_info* const info) noexcept;
    static s32 set_baseparameter_info(u32 const index, baseparameter_info const* const info) noexcept;
    static s32 set_pq_tuning_info(struct pq_tuning_info* const info) noexcept;
    static s32 get_pq_tuning_info(struct pq_tuning_info* const info) noexcept;
    static s32 get_csc_info(struct csc_info* const csc) noexcept;
    static s32 set_csc_info(struct csc_info const* const csc) noexcept;
    static s32 get_dci_info(struct dci_info* const dci) noexcept;
    static s32 set_dci_info(struct dci_info const* const dci) noexcept;
    static s32 get_acm_info(struct acm_info* const acm) noexcept;
    static s32 set_acm_info(struct acm_info const* const acm) noexcept;
    static s32 get_pq_tuning_gamma(struct gamma_lut_data* const data) noexcept;
    static s32 set_pq_tuning_gamma(struct gamma_lut_data const* const data) noexcept;
    static s32 get_pq_factory_info(struct pq_factory_info* const info) noexcept;
    static s32 set_pq_factory_info(struct pq_factory_info* const info) noexcept;
    static s32 get_pq_sharp_info(struct pq_sharp_info* const info) noexcept;
    static s32 set_pq_sharp_info(struct pq_sharp_info* const info) noexcept;
    static s32 get_version(u16* const major_version, u16* const minor_version) noexcept;
    static s32 get_aipq_info(struct aipq_info* const info) noexcept;
    static s32 set_aipq_info(struct aipq_info* const info) noexcept;

private:
    static std::string const get_baseparameter_file() noexcept;
    static u32 get_crc32(u8 const* const buf, u32 const size) noexcept;
};

// PRQA S 1051,2300 --
//} // namespace android

#endif
