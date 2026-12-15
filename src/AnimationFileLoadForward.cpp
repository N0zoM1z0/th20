#include "SprtCtrlInf.hpp"
namespace th20 {
SprtGroupInf* SprtCtrlInf::load_file(
        std::int32_t index,const char* filename) {
    return find_or_load_file_44eb30(index,filename);
}
}
