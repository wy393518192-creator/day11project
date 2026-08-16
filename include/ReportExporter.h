#ifndef REPORT_EXPORTER_H
#define REPORT_EXPORTER_H

#include <string>

/**
 * @brief 报表导出器
 * 作用：负责将课程信息和选课信息导出为 CSV 文件，方便管理者进行统计、审查和文档保存。
 * 用在：管理员报表统计、课程数据导出、选课情况汇总等功能。
 * 中文含义：它是系统中的“数据输出器”，将内部数据整理成便于查看和保存的报表文件。
 */
class ReportExporter {
public:
    // 导出课程列表为 CSV 文件：用于生成课程清单报表。
    bool exportCoursesCsv(const std::string& filePath) const;

    // 导出选课记录为 CSV 文件：用于生成学生选课统计报表。
    bool exportSelectionsCsv(const std::string& filePath) const;
};

#endif // REPORT_EXPORTER_H
