#include "Course.h"

/**
 * @brief 课程对象构造函数
 * 作用：用完整参数创建一门课程对象，储存课程的关键字段信息。
 * 用在：教师发布课程、课程初始化、课程列表构建以及选课时的信息校验。
 * 中文含义：这是把“课程内容”装进对象的关键步骤，相当于把一门课程的元数据整理好。
 */
Course::Course(const std::string& name,
               double credit,
               const std::string& semester,
               int capacity,
               const std::string& schedule,
               const std::string& teacherId)
    : name_(name),
      credit_(credit),
      semester_(semester),
      capacity_(capacity),
      schedule_(schedule),
      teacherId_(teacherId)
{
}

/**
 * @brief 获取课程名称
 * 作用：返回课程名称，通常用于展示课程列表、匹配课程名称和筛选课程。
 * 用在：浏览课程、选课、教师查看自己的课程等功能。
 * 中文含义：这是课程的“名称字段访问器”，用来读取课程的名字。
 */
const std::string& Course::getName() const
{
    return name_;
}

/**
 * @brief 获取课程学分
 * 作用：返回课程学分，便于界面展示和后续计分逻辑的使用。
 * 用在：课程详情页、培养方案展示、学分统计等功能。
 * 中文含义：这用于读取课程的“学分值”，类似考试成绩表中的学分信息。
 */
double Course::getCredit() const
{
    return credit_;
}

/**
 * @brief 获取课程学期
 * 作用：返回该课程所属学期，用于排序和筛选教学计划。
 * 用在：学生选课、教师查看教学计划、课程安排管理等功能。
 * 中文含义：这是课程的“学期信息”，用于区分不同学期的教学安排。
 */
const std::string& Course::getSemester() const
{
    return semester_;
}

/**
 * @brief 获取课程容量
 * 作用：返回该课程允许的最大选课人数，用来判断一门课有没有满员。
 * 用在：选课校验、容量判断、课程管理功能中。
 * 中文含义：这是课程的“人数上限”，用于控制课程是否可选。
 */
int Course::getCapacity() const
{
    return capacity_;
}

/**
 * @brief 获取课程上课时间
 * 作用：返回课程安排时间，便于学生与其他已选课程做时间冲突检测。
 * 用在：选课冲突校验、课程展示、教学计划查看等功能。
 * 中文含义：这是课程的“时间表”，用于判断是否两门课在同一时间段冲突。
 */
const std::string& Course::getSchedule() const
{
    return schedule_;
}

/**
 * @brief 获取授课教师编号
 * 作用：返回负责该课程的教师编号，便于关联教师和课程。
 * 用在：课程发布、教师端查看课程、课程详情查询等功能。
 * 中文含义：这是课程的“授课教师字段”，用来建立课程和教师之间的对应关系。
 */
const std::string& Course::getTeacherId() const
{
    return teacherId_;
}
