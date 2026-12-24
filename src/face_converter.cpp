#include "face_converter.h"

#include <cerrno>
#include <cstring>
#include <stdexcept>

namespace l4w {

std::string Convertor::face_to_string(face f) {
  switch (f) {
  case face_utf8:
    return "utf-8";
  case face_gb2312:
    return "gb2312";
  case face_big5:
    return "big5";
  case face_gbk:
    return "gbk";
  }
  throw std::invalid_argument("未知的字符集枚举值");
}

Convertor::Convertor(face in_face, face out_face) {
  _iconv = iconv_open(
      face_to_string(out_face).c_str(), face_to_string(in_face).c_str());
  if (_iconv == (iconv_t)-1) {
    _iconv = nullptr;
    throw std::runtime_error("iconv_open 失败，无法打开指定的字符集转换");
  }
}

Convertor::~Convertor() {
  if (_iconv != nullptr && _iconv != (iconv_t)-1) {
    iconv_close(_iconv);
  }
  _iconv = nullptr;
}

std::string Convertor::convert(std::string const& src) {
  if (_iconv == nullptr) {
    throw std::runtime_error("字符集转换器未初始化");
  }
  if (src.empty()) {
    throw std::runtime_error("转换输入的字符串是空的");
  }
  char const* sz_src = src.c_str();
  size_t len_src = src.size();
  std::string result;
  while (len_src > 0) {
    std::size_t capacity = len_src * 3;
    char* buf = new char[capacity];
    std::memset(buf, 0, capacity);
    char* sz_dst = buf;
    size_t len_dst = capacity;
    errno = 0;
    auto err = iconv(
        _iconv, const_cast<char**>(&sz_src), &len_src, &sz_dst, &len_dst);
    // 保留本轮已经转换出的字节，避免 E2BIG 重试时丢失前缀
    result.append(buf, static_cast<std::size_t>(sz_dst - buf));
    delete[] buf;
    if (err == (size_t)-1) {
      if (errno == E2BIG) {
        // 输出缓冲区不足，继续转换剩余输入
        continue;
      }
      // 复位转换状态，避免影响后续调用
      iconv(_iconv, nullptr, nullptr, nullptr, nullptr);
      throw std::runtime_error("iconv转换函数返回值异常");
    }
    break;
  }
  return result;
}

} // namespace l4w