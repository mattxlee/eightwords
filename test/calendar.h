#ifndef L4W_CALENDAR_DATA_
#define L4W_CALENDAR_DATA_

#include <sqlite3.h>

#include <string>

#include "calendar_type.h"

namespace l4w {

class Calendar {
public:
  explicit Calendar(std::string const& dbFile);
  ~Calendar();

  Calendar(Calendar const&) = delete;
  Calendar& operator=(Calendar const&) = delete;

  Calendar(Calendar&& rhs) noexcept;
  Calendar& operator=(Calendar&& rhs) noexcept;

  CalendarDay queryChineseDay(int year, int month, int day);

private:
  void CC(int ret);

private:
  sqlite3* m_sqlite3 = nullptr;
};

} // namespace l4w

#endif