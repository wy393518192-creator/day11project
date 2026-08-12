#ifndef REPORT_EXPORTER_H
#define REPORT_EXPORTER_H

#include <string>

class ReportExporter {
public:
    bool exportCoursesCsv(const std::string& filePath) const;
    bool exportSelectionsCsv(const std::string& filePath) const;
};

#endif // REPORT_EXPORTER_H
