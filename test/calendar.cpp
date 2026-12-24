#include <memory>
#include <sstream>

#include "calendar.h"

namespace l4w {

namespace {

struct StmtDeleter {
  void operator()(sqlite3_stmt* stmt) const {
    sqlite3_finalize(stmt);
  }
};

typedef std::unique_ptr<sqlite3_stmt, StmtDeleter> StmtPtr;

} // namespace

Calendar::Calendar(std::string const& dbFile) {
  int ret = sqlite3_open(dbFile.c_str(), &m_sqlite3);
  if (ret != SQLITE_OK) {
    std::string err = m_sqlite3 ? sqlite3_errmsg(m_sqlite3) : "未知错误";
    if (m_sqlite3) {
      sqlite3_close(m_sqlite3);
      m_sqlite3 = nullptr;
    }
    throw std::runtime_error("sqlite error: " + err);
  }
}

Calendar::~Calendar() {
  if (m_sqlite3) {
    try {
      CC(sqlite3_close(m_sqlite3));
    } catch (...) { }
    m_sqlite3 = nullptr;
  }
}

Calendar::Calendar(Calendar&& rhs) noexcept
    : m_sqlite3(rhs.m_sqlite3) {
  rhs.m_sqlite3 = nullptr;
}

Calendar& Calendar::operator=(Calendar&& rhs) noexcept {
  if (&rhs != this) {
    if (m_sqlite3) {
      sqlite3_close(m_sqlite3);
    }
    m_sqlite3 = rhs.m_sqlite3;
    rhs.m_sqlite3 = nullptr;
  }
  return *this;
}

CalendarDay Calendar::queryChineseDay(int year, int month, int day) {
  sqlite3_stmt* rawStmt = nullptr;
  CC(sqlite3_prepare(m_sqlite3,
      "select cn_year, cn_month, cn_day from calendar where `year` = ? and "
      "`month` = ? and `day` = ?",
      -1, &rawStmt, nullptr));
  StmtPtr stmt(rawStmt);
  CC(sqlite3_bind_int(stmt.get(), 1, year));
  CC(sqlite3_bind_int(stmt.get(), 2, month));
  CC(sqlite3_bind_int(stmt.get(), 3, day));

  CalendarDay chinaDay;

  int ret = sqlite3_step(stmt.get());
  if (ret == SQLITE_ROW) {
    // 找到
    chinaDay.chinaYear
        = reinterpret_cast<char const*>(sqlite3_column_text(stmt.get(), 0));
    chinaDay.chinaMonth
        = reinterpret_cast<char const*>(sqlite3_column_text(stmt.get(), 1));
    chinaDay.chinaDay
        = reinterpret_cast<char const*>(sqlite3_column_text(stmt.get(), 2));
  } else {
    throw std::runtime_error("无法查询农历");
  }

  return chinaDay;
}

void Calendar::CC(int ret) {
  if (ret == SQLITE_OK || ret == SQLITE_DONE) {
    return;
  }

  std::stringstream ssErr;
  ssErr << "sqlite error: " << sqlite3_errmsg(m_sqlite3);
  throw std::runtime_error(ssErr.str());
}

} // namespace l4w