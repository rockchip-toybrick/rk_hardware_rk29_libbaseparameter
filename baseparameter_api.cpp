// 
// Copyright 2021 Rockchip Electronics S.LSI Co. LTD
//
// Licensed under the Apache License, Version 2.0 (the "License");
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

#include "baseparameter_api.h"
#include <vector>
#include <array>

#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG , "baseparameter_api", __VA_ARGS__)  // PRQA S 1074

//namespace android {
// PRQA S 1051,2300,2000 ++   

constexpr size_t BASEPARAMETER_IMAGE_SIZE {1024U*1024U};
constexpr off_t  BACKUP_OFFSET {512*1024};

constexpr u32 const crc32_table[] {
 0x00000000U, 0x77073096U, 0xEE0E612CU, 0x990951BAU,
 0x076DC419U, 0x706AF48FU, 0xE963A535U, 0x9E6495A3U,
 0x0EDB8832U, 0x79DCB8A4U, 0xE0D5E91EU, 0x97D2D988U,
 0x09B64C2BU, 0x7EB17CBDU, 0xE7B82D07U, 0x90BF1D91U,
 0x1DB71064U, 0x6AB020F2U, 0xF3B97148U, 0x84BE41DEU,
 0x1ADAD47DU, 0x6DDDE4EBU, 0xF4D4B551U, 0x83D385C7U,
 0x136C9856U, 0x646BA8C0U, 0xFD62F97AU, 0x8A65C9ECU,
 0x14015C4FU, 0x63066CD9U, 0xFA0F3D63U, 0x8D080DF5U,
 0x3B6E20C8U, 0x4C69105EU, 0xD56041E4U, 0xA2677172U,
 0x3C03E4D1U, 0x4B04D447U, 0xD20D85FDU, 0xA50AB56BU,
 0x35B5A8FAU, 0x42B2986CU, 0xDBBBC9D6U, 0xACBCF940U,
 0x32D86CE3U, 0x45DF5C75U, 0xDCD60DCFU, 0xABD13D59U,
 0x26D930ACU, 0x51DE003AU, 0xC8D75180U, 0xBFD06116U,
 0x21B4F4B5U, 0x56B3C423U, 0xCFBA9599U, 0xB8BDA50FU,
 0x2802B89EU, 0x5F058808U, 0xC60CD9B2U, 0xB10BE924U,
 0x2F6F7C87U, 0x58684C11U, 0xC1611DABU, 0xB6662D3DU,
 0x76DC4190U, 0x01DB7106U, 0x98D220BCU, 0xEFD5102AU,
 0x71B18589U, 0x06B6B51FU, 0x9FBFE4A5U, 0xE8B8D433U,
 0x7807C9A2U, 0x0F00F934U, 0x9609A88EU, 0xE10E9818U,
 0x7F6A0DBBU, 0x086D3D2DU, 0x91646C97U, 0xE6635C01U,
 0x6B6B51F4U, 0x1C6C6162U, 0x856530D8U, 0xF262004EU,
 0x6C0695EDU, 0x1B01A57BU, 0x8208F4C1U, 0xF50FC457U,
 0x65B0D9C6U, 0x12B7E950U, 0x8BBEB8EAU, 0xFCB9887CU,
 0x62DD1DDFU, 0x15DA2D49U, 0x8CD37CF3U, 0xFBD44C65U,
 0x4DB26158U, 0x3AB551CEU, 0xA3BC0074U, 0xD4BB30E2U,
 0x4ADFA541U, 0x3DD895D7U, 0xA4D1C46DU, 0xD3D6F4FBU,
 0x4369E96AU, 0x346ED9FCU, 0xAD678846U, 0xDA60B8D0U,
 0x44042D73U, 0x33031DE5U, 0xAA0A4C5FU, 0xDD0D7CC9U,
 0x5005713CU, 0x270241AAU, 0xBE0B1010U, 0xC90C2086U,
 0x5768B525U, 0x206F85B3U, 0xB966D409U, 0xCE61E49FU,
 0x5EDEF90EU, 0x29D9C998U, 0xB0D09822U, 0xC7D7A8B4U,
 0x59B33D17U, 0x2EB40D81U, 0xB7BD5C3BU, 0xC0BA6CADU,
 0xEDB88320U, 0x9ABFB3B6U, 0x03B6E20CU, 0x74B1D29AU,
 0xEAD54739U, 0x9DD277AFU, 0x04DB2615U, 0x73DC1683U,
 0xE3630B12U, 0x94643B84U, 0x0D6D6A3EU, 0x7A6A5AA8U,
 0xE40ECF0BU, 0x9309FF9DU, 0x0A00AE27U, 0x7D079EB1U,
 0xF00F9344U, 0x8708A3D2U, 0x1E01F268U, 0x6906C2FEU,
 0xF762575DU, 0x806567CBU, 0x196C3671U, 0x6E6B06E7U,
 0xFED41B76U, 0x89D32BE0U, 0x10DA7A5AU, 0x67DD4ACCU,
 0xF9B9DF6FU, 0x8EBEEFF9U, 0x17B7BE43U, 0x60B08ED5U,
 0xD6D6A3E8U, 0xA1D1937EU, 0x38D8C2C4U, 0x4FDFF252U,
 0xD1BB67F1U, 0xA6BC5767U, 0x3FB506DDU, 0x48B2364BU,
 0xD80D2BDAU, 0xAF0A1B4CU, 0x36034AF6U, 0x41047A60U,
 0xDF60EFC3U, 0xA867DF55U, 0x316E8EEFU, 0x4669BE79U,
 0xCB61B38CU, 0xBC66831AU, 0x256FD2A0U, 0x5268E236U,
 0xCC0C7795U, 0xBB0B4703U, 0x220216B9U, 0x5505262FU,
 0xC5BA3BBEU, 0xB2BD0B28U, 0x2BB45A92U, 0x5CB36A04U,
 0xC2D7FFA7U, 0xB5D0CF31U, 0x2CD99E8BU, 0x5BDEAE1DU,
 0x9B64C2B0U, 0xEC63F226U, 0x756AA39CU, 0x026D930AU,
 0x9C0906A9U, 0xEB0E363FU, 0x72076785U, 0x05005713U,
 0x95BF4A82U, 0xE2B87A14U, 0x7BB12BAEU, 0x0CB61B38U,
 0x92D28E9BU, 0xE5D5BE0DU, 0x7CDCEFB7U, 0x0BDBDF21U,
 0x86D3D2D4U, 0xF1D4E242U, 0x68DDB3F8U, 0x1FDA836EU,
 0x81BE16CDU, 0xF6B9265BU, 0x6FB077E1U, 0x18B74777U,
 0x88085AE6U, 0xFF0F6A70U, 0x66063BCAU, 0x11010B5CU,
 0x8F659EFFU, 0xF862AE69U, 0x616BFFD3U, 0x166CCF45U,
 0xA00AE278U, 0xD70DD2EEU, 0x4E048354U, 0x3903B3C2U,
 0xA7672661U, 0xD06016F7U, 0x4969474DU, 0x3E6E77DBU,
 0xAED16A4AU, 0xD9D65ADCU, 0x40DF0B66U, 0x37D83BF0U,
 0xA9BCAE53U, 0xDEBB9EC5U, 0x47B2CF7FU, 0x30B5FFE9U,
 0xBDBDF21CU, 0xCABAC28AU, 0x53B39330U, 0x24B4A3A6U,
 0xBAD03605U, 0xCDD70693U, 0x54DE5729U, 0x23D967BFU,
 0xB3667A2EU, 0xC4614AB8U, 0x5D681B02U, 0x2A6F2B94U,
 0xB40BBE37U, 0xC30C8EA1U, 0x5A05DF1BU, 0x2D02EF8DU
};

static pthread_rwlock_t rwlock;

static void rdlock() noexcept {
    if (pthread_rwlock_rdlock(&rwlock) != 0) {
        LOGD("pthread_rwlock_rdlock failed");  // PRQA S 3803
    }
}

static void wrlock() noexcept {
    if (pthread_rwlock_wrlock(&rwlock) != 0) {
        LOGD("pthread_rwlock_wrlock failed");  // PRQA S 3803
    }
}

static void unlock() noexcept {
    if (pthread_rwlock_unlock(&rwlock) != 0) {
        LOGD("pthread_rwlock_unlock failed");  // PRQA S 3803
    }
}

baseparameter_api::baseparameter_api() noexcept {
    if (pthread_rwlock_init(&rwlock, nullptr) != 0) {
        LOGD("pthread_rwlock_init failed");  // PRQA S 3803
    }
}

baseparameter_api::~baseparameter_api() noexcept {
    if (pthread_rwlock_destroy(&rwlock) != 0) {
        LOGD("pthread_rwlock_destroy failed");  // PRQA S 3803
    }
}

bool baseparameter_api::have_baseparameter() noexcept {
    if(get_baseparameter_file().empty()) {
        return false;
    }else {
        return true;
    }
}

s32 baseparameter_api::dump_baseparameter(s8 const* const file_path) noexcept {
    s32 file;
    ssize_t ret;
    std::string const baseparameterfile { get_baseparameter_file() };
    if (baseparameterfile.empty()) {
        sync();
        return -ENOENT;
    }
    rdlock();
    file = open(baseparameterfile.c_str(), O_RDWR);  // PRQA S 3600
    if (file < 0) {
        LOGD("base paramter file can not be opened \n");  // PRQA S 3803
        sync();
        unlock();
        return -EIO;
    }
    std::vector<s8> data(BASEPARAMETER_IMAGE_SIZE);
    ret = lseek(file, 0L, SEEK_SET);
    if (ret < 0) {
        LOGD("fail to lseek");  // PRQA S 3803
    }
    ret = read(file, data.data(), BASEPARAMETER_IMAGE_SIZE);
    if (ret < 0) {
        LOGD("fail to read");  // PRQA S 3803
        sync();
        ret = close(file);
        if (ret < 0) {
            LOGD("fail to close");  // PRQA S 3803
        }
        unlock();
        return -EIO;
    }
    ret = close(file);
    if (ret < 0) {
        LOGD("fail to close");  // PRQA S 3803
    }
    unlock();
    file = open(file_path, O_CREAT | O_WRONLY, 0666); // PRQA S 3600
    if (file < 0) {
        LOGD("fail to open");  // PRQA S 3803
        return -EIO;
    }
    ret = lseek(file, static_cast<off_t>(BASEPARAMETER_IMAGE_SIZE-1U), SEEK_SET);
    if (ret < 0) {
        LOGD("fail to lseek");  // PRQA S 3803
    }
    ret = write(file, "\0", 1U);
    if (ret < 0) {
        LOGD("fail to write");  // PRQA S 3803
        sync();
        ret = close(file);
        if (ret < 0) {
            LOGD("fail to close");  // PRQA S 3803
        }
        return -EIO;
    }
    ret = lseek(file, 0L, SEEK_SET);
    if (ret < 0) {
        LOGD("fail to lseek");  // PRQA S 3803
    }
    ret = write(file, data.data(), BASEPARAMETER_IMAGE_SIZE);
    if (ret < 0) {
        LOGD("fail to write");  // PRQA S 3803
    }
    ret = fsync(file);
    if (ret < 0) {
        LOGD("fail to fsync");  // PRQA S 3803
    }
    ret = close(file);
    if (ret < 0) {
        LOGD("fail to close");  // PRQA S 3803
    }
    LOGD("dump_baseparameter %s success\n", file_path);  // PRQA S 3803

    return 0;
}

std::string const baseparameter_api::get_baseparameter_file() noexcept {
    s32 i { 0 };
    while (device_template[i] != nullptr) {
        if (access(device_template[i], R_OK | W_OK) == 0) {
            return device_template[i];
        }
        i++;
    }
    return nullptr;
}

s32 baseparameter_api::get_disp_info(u32 const connector_type, u32 const connector_id, struct disp_info* const info) noexcept {
    disp_header headers[8] {};
    ssize_t ret;
    s32 i;
    bool found { false };
    std::string const baseparameterfile { get_baseparameter_file() };
    if (baseparameterfile.empty()) {
        sync();
        return -ENOENT;
    }
    rdlock();
    s32 const file { open(baseparameterfile.c_str(), O_RDWR) };  // PRQA S 3600
    if (file < 0) {
        LOGD("base paramter file can not be opened \n");  // PRQA S 3803
        sync();
        unlock();
        return -EIO;
    }

    ret = lseek(file, 8, SEEK_SET);
    if (ret < 0) {
        LOGD("fail to lseek");  // PRQA S 3803
    }
    ret = read(file, &headers, sizeof(disp_header) * 8U);
    if(ret < 0){
        sync();
        ret = close(file);
        if (ret < 0) {
            LOGD("fail to close");  // PRQA S 3803
        }
        unlock();
        return -EIO;
    }
    for(i = 0; i < 8; i++) {
        if((connector_id == headers[i].connector_id) && (connector_type == headers[i].connector_type)) {
            found = true;
            break;
        }
    }
    if(found){
        ret = lseek(file, static_cast<off_t>(headers[i].offset), SEEK_SET);
        if (ret < 0) {
            LOGD("fail to lseek");  // PRQA S 3803
        }
        ret = read(file, info, sizeof(disp_info));
        if(ret < 0){
            sync();
            ret = close(file);
            if (ret < 0) {
                LOGD("fail to close");  // PRQA S 3803
            }
            unlock();
            return -EIO;
        }
        u32 const crc { get_crc32((u8 *)info, sizeof(disp_info) - sizeof(u32)) };
        if(crc != info->crc){
            LOGD("crc32 error");  // PRQA S 3803
            sync();
            ret = close(file);
            if (ret < 0) {
                LOGD("fail to close");  // PRQA S 3803
            }
            unlock();
            return -EPERM;
        }
    } else {
        LOGD("no connector_type and connector_id found");  // PRQA S 3803
        sync();
        ret = close(file);
        if (ret < 0) {
            LOGD("fail to close");  // PRQA S 3803
        }
        unlock();
        return -EINVAL;
    }
    sync();
    ret = close(file);
    if (ret < 0) {
        LOGD("fail to close");  // PRQA S 3803
    }
    unlock();
    return 0;
}

s32 baseparameter_api::set_disp_info(u32 const connector_type, u32 const connector_id, struct disp_info* const info) noexcept {
    std::array<disp_header, 8> headers;
    ssize_t ret;
    s32 i;
    bool found { false };
    u32 const crc32 { get_crc32((u8 *)info, sizeof(disp_info) - sizeof(u32)) };
    info->crc = crc32;
    std::string const baseparameterfile { get_baseparameter_file() };
    if (baseparameterfile.empty()) {
        sync();
        return -ENOENT;
    }
    wrlock();
    s32 const file { open(baseparameterfile.c_str(), O_RDWR) };  // PRQA S 3600
    if (file < 0) {
        LOGD("base paramter file can not be opened \n");  // PRQA S 3803
        sync();
        unlock();
        return -EIO;
    }

    ret = lseek(file, 8, SEEK_SET);
    if (ret < 0) {
        LOGD("fail to lseek");  // PRQA S 3803
    }
    ret = read(file, headers.data(), sizeof(disp_header) * 8U);
    if(ret < 0){
        LOGD("fail to read");  // PRQA S 3803
        sync();
        ret = close(file);
        if (ret < 0) {
            LOGD("fail to close");  // PRQA S 3803
        }
        unlock();
        return -EIO;
    }

    for(i = 0; i < 8; i++) {
        if((connector_id == headers[i].connector_id) && (connector_type == headers[i].connector_type)) {
            found = true;
            break;
        }
    }
    if(found){
        ret = lseek(file, static_cast<off_t>(headers[i].offset), SEEK_SET);
        if (ret < 0) {
            LOGD("fail to lseek");  // PRQA S 3803
        }
        ret = write(file, (s8*)(info), sizeof(disp_info));
        if (ret < 0) {
             LOGD("fail to write");  // PRQA S 3803
             sync();
             ret = close(file);
             if (ret < 0) {
                 LOGD("fail to close");  // PRQA S 3803
             }
             unlock();
             return -EIO;
        }
    }else {
        LOGD("no connector_type and connector_id found");  // PRQA S 3803
        sync();
        ret = close(file);
        if (ret < 0) {
            LOGD("fail to close");  // PRQA S 3803
        }
        unlock();
        return -EINVAL;
    }
    ret = fsync(file);
    if (ret < 0) {
        LOGD("fail to fsync");  // PRQA S 3803
    }
    ret = close(file);
    if (ret < 0) {
        LOGD("fail to close");  // PRQA S 3803
    }
    unlock();
    return 0;
}

u16 baseparameter_api::get_brightness(u32 const connector_type, u32 const connector_id) noexcept {
    struct disp_info info;
    s32 const ret { get_disp_info(connector_type, connector_id, &info) };
    if(ret < 0){
        return DEFAULT_BRIGHTNESS;
    }else {
        return info.bcsh_info.brightness;
    }
}

u16 baseparameter_api::get_contrast(u32 const connector_type, u32 const connector_id) noexcept {
    struct disp_info info;
    s32 const ret { get_disp_info(connector_type, connector_id, &info) };
    if(ret < 0){
        return DEFAULT_CONTRAST;
    }else {
        return info.bcsh_info.contrast;
    }
}

u16 baseparameter_api::get_saturation(u32 const connector_type, u32 const connector_id) noexcept {
    struct disp_info info;
    s32 const ret { get_disp_info(connector_type, connector_id, &info) };
    if(ret < 0){
        return DEFAULT_SATURATION;
    }else {
        return info.bcsh_info.saturation;
    }
}

u16 baseparameter_api::get_hue(u32 const connector_type, u32 const connector_id) noexcept {
    struct disp_info info;
    s32 const ret { get_disp_info(connector_type, connector_id, &info) };
    if(ret < 0){
        return DEFAULT_HUE;
    }else {
        return info.bcsh_info.hue;
    }
}

s32 baseparameter_api::set_brightness(u32 const connector_type, u32 const connector_id, u16 const value) noexcept {
    struct disp_info info;
    s32 const ret { get_disp_info(connector_type, connector_id, &info) };
    if(ret < 0){
        return ret;
    }else {
        info.bcsh_info.brightness = value;
        return set_disp_info(connector_type, connector_id, &info);
    }
}

s32 baseparameter_api::set_contrast(u32 const connector_type, u32 const connector_id, u16 const value) noexcept {
    struct disp_info info;
    s32 const ret { get_disp_info(connector_type, connector_id, &info) };
    if(ret < 0){
        return ret;
    }else {
        info.bcsh_info.contrast = value;
        return set_disp_info(connector_type, connector_id, &info);
    }
}

s32 baseparameter_api::set_saturation(u32 const connector_type, u32 const connector_id, u16 const value) noexcept {
    struct disp_info info;
    s32 const ret { get_disp_info(connector_type, connector_id, &info) };
    if(ret < 0){
        return ret;
    }else {
        info.bcsh_info.saturation = value;
        return set_disp_info(connector_type, connector_id, &info);
    }
}

s32 baseparameter_api::set_hue(u32 const connector_type, u32 const connector_id, u16 const value) noexcept {
    struct disp_info info;
    s32 const ret { get_disp_info(connector_type, connector_id, &info) };
    if(ret < 0){
        return ret;
    }else {
        info.bcsh_info.hue = value;
        return set_disp_info(connector_type, connector_id, &info);
    }
}

s32 baseparameter_api::get_screen_info(u32 const connector_type, u32 const connector_id, s32 const index, struct screen_info* const info) noexcept {
    struct disp_info disp;
    s32 const ret { get_disp_info(connector_type, connector_id, &disp) };
    if(ret < 0){
        return ret;
    } else {
        memcpy(info, &(disp.screen_info[index]) ,sizeof(screen_info));  //PRQA S 3803,4127
        return 0;
    }
}

s32 baseparameter_api::set_screen_info(u32 const connector_type, u32 const connector_id, s32 const index, struct screen_info const* const info) noexcept {
    struct disp_info disp;
    s32 const ret { get_disp_info(connector_type, connector_id, &disp) };
    if(ret < 0){
        return ret;
    }else {
        memcpy(&(disp.screen_info[index]), info, sizeof(screen_info));  //PRQA S 3803,4127
        return set_disp_info(connector_type, connector_id, &disp);
    }
}

s32 baseparameter_api::get_overscan_info(u32 const connector_type, u32 const connector_id, struct overscan_info* const info) noexcept {
    struct disp_info disp;
    s32 const ret { get_disp_info(connector_type, connector_id, &disp) };
    if(ret < 0){
        return ret;
    }else {
        memcpy(info, &(disp.overscan_info) ,sizeof(overscan_info));  //PRQA S 3803,4127
        return 0;
    }
}

s32 baseparameter_api::set_overscan_info(u32 const connector_type, u32 const connector_id, struct overscan_info const* const info) noexcept {
    struct disp_info disp;
    s32 const ret { get_disp_info(connector_type, connector_id, &disp) };
    if(ret < 0){
        return ret;
    }else {
        memcpy(&(disp.overscan_info), info, sizeof(overscan_info));  //PRQA S 3803,4127
        return set_disp_info(connector_type, connector_id, &disp);
    }
}

s32 baseparameter_api::get_gamma_lut_data(u32 const connector_type, u32 const connector_id, struct gamma_lut_data* const data) noexcept {
    struct disp_info disp;
    s32 const ret { get_disp_info(connector_type, connector_id, &disp) };
    if(ret < 0){
        return ret;
    }else {
        memcpy(data, &(disp.gamma_lut_data) ,sizeof(gamma_lut_data));  //PRQA S 3803,4127
        return 0;
    }
}
s32 baseparameter_api::set_gamma_lut_data(u32 const connector_type, u32 const connector_id, struct gamma_lut_data const* const data) noexcept {
    struct disp_info disp;
    s32 const ret { get_disp_info(connector_type, connector_id, &disp) };
    if(ret < 0){
        return ret;
    }else {
        memcpy(&(disp.gamma_lut_data), data, sizeof(gamma_lut_data));  //PRQA S 3803,4127
        return set_disp_info(connector_type, connector_id, &disp);
    }
}

s32 baseparameter_api::get_cubic_lut_data(u32 const connector_type, u32 const connector_id, struct cubic_lut_data* const data) noexcept {
    struct disp_info disp;
    s32 const ret { get_disp_info(connector_type, connector_id, &disp) };
    if(ret < 0){
        return ret;
    }else {
        memcpy(data, &(disp.cubic_lut_data) ,sizeof(cubic_lut_data));  //PRQA S 3803,4127
        return 0;
    }
}
s32 baseparameter_api::set_cubic_lut_data(u32 const connector_type, u32 const connector_id, struct cubic_lut_data const* const data) noexcept {
    struct disp_info disp;
    s32 const ret { get_disp_info(connector_type, connector_id, &disp) };
    if(ret < 0){
        return ret;
    }else {
        memcpy(&(disp.cubic_lut_data), data, sizeof(cubic_lut_data));  //PRQA S 3803,4127
        return set_disp_info(connector_type, connector_id, &disp);
    }
}

s32 baseparameter_api::set_disp_header(u32 const index, u32 const connector_type, u32 const connector_id) noexcept {
    disp_header header {};
    ssize_t ret;
    s32 file;
    off_t offset;

    std::string const baseparameterfile { get_baseparameter_file() };
    if (baseparameterfile.empty()) {
        sync();
        return -ENOENT;
    }
    wrlock();
    file = open(baseparameterfile.c_str(), O_RDWR);  // PRQA S 3600
    if (file < 0) {
        LOGD("baseparamter file can not be opened \n");  // PRQA S 3803
        sync();
        unlock();
        return -EIO;
    }

    offset = static_cast<off_t>(8) +
         static_cast<off_t>(index) *
         static_cast<off_t>(sizeof(disp_header));
    ret = lseek(file, offset, SEEK_SET);
    if (ret < 0) {
        LOGD("fail to lseek");  // PRQA S 3803
    }
    ret = read(file, &header, sizeof(disp_header));
    if (ret < 0) {
        LOGD("fail to read");  // PRQA S 3803
    }
    header.connector_id = connector_id;
    header.connector_type = connector_type;
    ret = lseek(file, offset, SEEK_SET);
    if (ret < 0) {
        LOGD("fail to lseek");  // PRQA S 3803
    }
    ret = write(file, (s8*)&(header), sizeof(disp_header));
    if (ret < 0) {
        LOGD("fail to write");  // PRQA S 3803
        sync();
        ret = close(file);
        if (ret < 0) {
            LOGD("fail to close");  // PRQA S 3803
        }
        unlock();
        return -EIO;
    }
    ret = fsync(file);
    if (ret < 0) {
        LOGD("fail to fsync");  // PRQA S 3803
    }
    ret = close(file);
    if (ret < 0) {
        LOGD("fail to close");  // PRQA S 3803
    }
    unlock();
    return 0;
}

bool baseparameter_api::validate() noexcept {
    s32 file;
    ssize_t ret;
    std::vector<s8> head_flag(5U);
    std::string const baseparameterfile { get_baseparameter_file() };
    if (baseparameterfile.empty()) {
        sync();
        return false;
    }
    rdlock();
    file = open(baseparameterfile.c_str(), O_RDWR);  // PRQA S 3600
    if (file < 0) {
        LOGD("baseparamter file can not be opened \n");  // PRQA S 3803
        sync();
        unlock();
        return false;
    }
    ret = lseek(file, 0, SEEK_SET);
    if (ret < 0) {
        LOGD("fail to lseek");  // PRQA S 3803
    }
    ret = read(file, static_cast<void*>(head_flag.data()), 4U);
    if (ret < 0) {
        LOGD("fail to read");  // PRQA S 3803
    }
    sync();
    ret = close(file);
    if (ret < 0) {
        LOGD("fail to close");  // PRQA S 3803
    }
    unlock();
    LOGD("validate head_flag %s", static_cast<s8*>(head_flag.data()));  // PRQA S 3803
    if (memcmp(static_cast<void*>(head_flag.data()), "BASP", 4U) == 0) {
        return true;
    } else {
        return false;
    }
}

u32 baseparameter_api::get_crc32(u8 const* const buf, u32 const size) noexcept {
    u32 i;
    u32 crc { 0xFFFFFFFFU};
    for (i = 0U; i < size; i++) {
        crc = crc32_table[(crc ^ buf[i]) & 0xFFU] ^ (crc >> 8U);
    }
    return crc^0xFFFFFFFFU;
}

s32 baseparameter_api::get_framebuffer_info(u32 const connector_type, u32 const connector_id, framebuffer_info* const info) noexcept {
    struct disp_info disp;
    s32 const ret { get_disp_info(connector_type, connector_id, &disp) };
    if(ret < 0){
        return ret;
    }else {
        memcpy(info, &(disp.framebuffer_info) ,sizeof(framebuffer_info));  //PRQA S 3803,4127
        return 0;
    }
}

s32 baseparameter_api::set_framebuffer_info(u32 const connector_type, u32 const connector_id, framebuffer_info const* const info) noexcept {
    struct disp_info disp;
    const s32 ret { get_disp_info(connector_type, connector_id, &disp) };
    if(ret < 0){
        return ret;
    }else {
        memcpy(&(disp.framebuffer_info), info, sizeof(framebuffer_info));  //PRQA S 3803,4127
        return set_disp_info(connector_type, connector_id, &disp);
    }
}

s32 baseparameter_api::get_all_disp_header(struct disp_header* const headers) noexcept {
    ssize_t ret;
    std::string const baseparameterfile { get_baseparameter_file() };
    if (baseparameterfile.empty()) {
        sync();
        return -ENOENT;
    }
    rdlock();
    s32 const file { open(baseparameterfile.c_str(), O_RDWR) };  // PRQA S 3600
    if (file < 0) {
        LOGD("base paramter file can not be opened \n");  // PRQA S 3803
        sync();
        unlock();
        return -EIO;
    }

    ret= lseek(file, 8, SEEK_SET);
    if (ret < 0) {
        LOGD("fail to lseek");  // PRQA S 3803
    }
    ret = read(file, headers, sizeof(disp_header) * 8U);
    if(ret < 0){
        sync();
        ret = close(file);
        if (ret < 0) {
            LOGD("fail to close");  // PRQA S 3803
        }
        unlock();
        return -EIO;
    }
    sync();
    ret = close(file);
    if (ret < 0) {
        LOGD("fail to close");  // PRQA S 3803
    }
    unlock();
    return 0;
}

s32 baseparameter_api::get_baseparameter_info(u32 const index, baseparameter_info* const info) noexcept {
    ssize_t ret;
    off_t offset;
    std::string const baseparameterfile { get_baseparameter_file() };
    if (baseparameterfile.empty()) {
        sync();
        return -ENOENT;
    }
    rdlock();
    s32 const file { open(baseparameterfile.c_str(), O_RDWR) };  // PRQA S 3600
    if (file < 0) {
        LOGD("base paramter file can not be opened \n");  // PRQA S 3803
        sync();
        unlock();
        return -EIO;
    }
    if(index == BASE_PARAMETER){
        offset = 0;
    } else {
        offset = BACKUP_OFFSET;
    }
    ret = lseek(file, offset, SEEK_SET);
    if (ret < 0) {
        LOGD("fail to lseek");  // PRQA S 3803
    }
    ret = read(file, info, sizeof(baseparameter_info));
    if(ret < 0){
        sync();
        ret = close(file);
        if (ret < 0) {
            LOGD("fail to close");  // PRQA S 3803
        }
        unlock();
        return -EIO;
    }
    sync();
    ret = close(file);
    if (ret < 0) {
        LOGD("fail to close");  // PRQA S 3803
    }
    unlock();
    return 0;
}

s32 baseparameter_api::set_baseparameter_info(u32 const index, baseparameter_info const* const info) noexcept {
    ssize_t ret;
    off_t offset;
    std::string const baseparameterfile { get_baseparameter_file() };
    if (baseparameterfile.empty()) {
        sync();
        return -ENOENT;
    }
    wrlock();
    s32 const file { open(baseparameterfile.c_str(), O_RDWR) };  // PRQA S 3600
    if (file < 0) {
        LOGD("base paramter file can not be opened \n");  // PRQA S 3803
        sync();
        unlock();
        return -EIO;
    }
    if(index == BASE_PARAMETER){
        offset = 0;
     } else {
        offset = BACKUP_OFFSET;
    }
    ret = lseek(file, offset, SEEK_SET);
    if (ret < 0) {
        LOGD("fail to lseek");  // PRQA S 3803
    }
    ret = write(file, (s8*)(info), sizeof(baseparameter_info));
    if (ret < 0) {
        LOGD("fail to write");  // PRQA S 3803
        sync();
        ret = close(file);
        if (ret < 0) {
            LOGD("fail to close");  // PRQA S 3803
        }
        unlock();
        return -EIO;
    }
    ret = fsync(file);
    if (ret < 0) {
        LOGD("fail to fsync");  // PRQA S 3803
    }
    ret = close(file);
    if (ret < 0) {
        LOGD("fail to close");  // PRQA S 3803
    }
    unlock();
    return 0;
}

s32 baseparameter_api::set_pq_tuning_info(struct pq_tuning_info* const info) noexcept {
    s32 ret;
    u32 const crc32 { get_crc32((u8 *)info, sizeof(pq_tuning_info) - sizeof(u32)) };
    info->crc = crc32;
    baseparameter_info base;
    ret = get_baseparameter_info(0U, &base);
    if(ret != 0) {
        return ret;
    }
    memcpy(&base.pq_tuning_info, info, sizeof(pq_tuning_info));  //PRQA S 3803,4127
    ret = set_baseparameter_info(0U, &base);
    return ret;
}

s32 baseparameter_api::get_pq_tuning_info(struct pq_tuning_info* const info) noexcept {
    baseparameter_info base;
    s32 const ret { get_baseparameter_info(0U, &base) };
    if (ret == 0) {
        memcpy(info, &base.pq_tuning_info, sizeof(pq_tuning_info));  //PRQA S 3803,4127
    }
    return ret;
}

s32 baseparameter_api::get_csc_info(struct csc_info* const csc) noexcept {
    struct pq_tuning_info param;
    s32 const ret { get_pq_tuning_info(&param) };
    if(ret < 0){
        return ret;
    }else {
        memcpy(csc, &param.csc ,sizeof(csc_info));  //PRQA S 3803,4127
        return 0;
    }
}

s32 baseparameter_api::set_csc_info(struct csc_info const* const csc) noexcept {
    struct pq_tuning_info param;
    s32 const ret { get_pq_tuning_info(&param) };
    if(ret < 0){
        return ret;
    }else {
        memcpy(&param.csc, csc, sizeof(csc_info));  //PRQA S 3803,4127
        return set_pq_tuning_info(&param);
    }
}

s32 baseparameter_api::get_dci_info(struct dci_info* const dci) noexcept {
    struct pq_tuning_info param;
    s32 const ret { get_pq_tuning_info(&param) };
    if(ret < 0){
        return ret;
    }else {
        memcpy(dci, &param.dci ,sizeof(dci_info));  //PRQA S 3803,4127
        return 0;
    }
}

s32 baseparameter_api::set_dci_info(struct dci_info const* const dci) noexcept {
    struct pq_tuning_info param;
    s32 const ret { get_pq_tuning_info(&param) };
    if(ret < 0){
        return ret;
    }else {
        memcpy(&param.dci, dci, sizeof(dci_info));  //PRQA S 3803,4127
        return set_pq_tuning_info(&param);
    }
}

s32 baseparameter_api::get_acm_info(struct acm_info* const acm) noexcept {
    struct pq_tuning_info param;
    s32 const ret { get_pq_tuning_info(&param) };
    if(ret < 0){
        return ret;
    }else {
        memcpy(acm, &param.acm ,sizeof(acm_info));  //PRQA S 3803,4127
        return 0;
    }
}

s32 baseparameter_api::set_acm_info(struct acm_info const* const acm) noexcept {
    struct pq_tuning_info param;
    s32 const ret { get_pq_tuning_info(&param) };
    if(ret < 0){
        return ret;
    }else {
        memcpy(&param.acm, acm, sizeof(acm_info));  //PRQA S 3803,4127
        return set_pq_tuning_info(&param);
    }
}

s32 baseparameter_api::get_pq_tuning_gamma(struct gamma_lut_data* const data) noexcept {
    struct pq_tuning_info param;
    s32 const ret { get_pq_tuning_info(&param) };
    if(ret < 0){
        return ret;
    }else {
        memcpy(data, &param.gamma ,sizeof(gamma_lut_data));  //PRQA S 3803,4127
        return 0;
    }
}

s32 baseparameter_api::set_pq_tuning_gamma(struct gamma_lut_data const* const data) noexcept {
    struct pq_tuning_info param;
    s32 const ret { get_pq_tuning_info(&param) };
    if(ret < 0){
        return ret;
    }else {
        memcpy(&param.gamma, data, sizeof(gamma_lut_data));  //PRQA S 3803,4127
        return set_pq_tuning_info(&param);
    }
}

s32 baseparameter_api::get_pq_factory_info(struct pq_factory_info* const info) noexcept {
    baseparameter_info base;
    s32 const ret { get_baseparameter_info(0U, &base) };
    if (ret == 0) {
        memcpy(info, &base.pq_factory_info, sizeof(pq_factory_info));  //PRQA S 3803,4127
    }
    return ret;
}

s32 baseparameter_api::set_pq_factory_info(struct pq_factory_info* const info) noexcept {
    s32 ret;
    u32 const crc32 { get_crc32((u8 *)info, sizeof(pq_factory_info) - sizeof(u32)) };
    info->crc = crc32;
    baseparameter_info base;
    ret = get_baseparameter_info(0U, &base);
    if(ret != 0) {
        return ret;
    }
    memcpy(&base.pq_factory_info, info, sizeof(pq_factory_info));  //PRQA S 3803,4127
    ret = set_baseparameter_info(0U, &base);
    return ret;
}

s32 baseparameter_api::get_pq_sharp_info(struct pq_sharp_info* const info) noexcept {
    baseparameter_info base;
    s32 const ret { get_baseparameter_info(0U, &base) };
    if (ret == 0) {
        memcpy(info, &base.pq_sharp_info, sizeof(pq_sharp_info));  //PRQA S 3803,4127
    }
    return ret;
}

s32 baseparameter_api::set_pq_sharp_info(struct pq_sharp_info* const info) noexcept {
    s32 ret;
    u32 const crc32 { get_crc32((u8 *)info, sizeof(pq_sharp_info) - sizeof(u32)) };
    info->crc = crc32;
    baseparameter_info base;
    ret = get_baseparameter_info(0U, &base);
    if(ret != 0) {
        return ret;
    }
    memcpy(&base.pq_sharp_info, info, sizeof(pq_sharp_info));  //PRQA S 3803,4127
    ret = set_baseparameter_info(0U, &base);
    return ret;
}

s32 baseparameter_api::get_version(u16* const major_version, u16* const minor_version) noexcept {
    baseparameter_info info;
    s32 const ret { get_baseparameter_info(0U, &info) };
    *major_version = info.major_version;
    *minor_version = info.minor_version;
    return ret;
}

s32 baseparameter_api::get_aipq_info(struct aipq_info* const info) noexcept {
    baseparameter_info base;
    s32 const ret { get_baseparameter_info(0U, &base) };
    if (ret == 0) {
        memcpy(info, &base.aipq_info, sizeof(aipq_info));  //PRQA S 3803,4127
    }
    return ret;
}

s32 baseparameter_api::set_aipq_info(struct aipq_info* const info) noexcept {
    s32 ret;
    u32 const crc32 { get_crc32((u8 *)info, sizeof(aipq_info) - sizeof(u32)) };
    info->crc = crc32;
    baseparameter_info base;
    ret = get_baseparameter_info(0U, &base);
    if(ret != 0) {
        return ret;
    }
    memcpy(&base.aipq_info, info, sizeof(aipq_info));  //PRQA S 3803,4127
    ret = set_baseparameter_info(0U, &base);
    return ret;
}

// PRQA S 1051,2300,2000 --
//} //namespace android