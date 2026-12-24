#ifndef L4W_FACE_CONVERTER_H_
#define L4W_FACE_CONVERTER_H_

#include <iconv.h>

#include <string>

namespace l4w {

enum face { face_utf8 = 0, face_gb2312, face_big5, face_gbk };

class Convertor {
public:
  static std::string face_to_string(face f);

  Convertor(face in_face, face out_face);
  ~Convertor();
  Convertor(Convertor const&) = delete;
  Convertor& operator=(Convertor const&) = delete;
  std::string convert(std::string const& src);

private:
  iconv_t _iconv = nullptr;
};

} // namespace l4w

#endif