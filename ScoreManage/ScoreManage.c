// ScoreManage.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>
#include <curses.h>  // 需要PDCurses库支持
#include <locale.h>  // 必须包含此头文件

// 最大学生数量和科目数量
#define MAX_STUDENTS 100
#define MAX_SUBJECTS 10
#define MAX_NAME_LEN 20
#define MAX_ID_LEN 20

// 学生结构体
typedef struct {
    char id[MAX_ID_LEN];        // 学号
    char name[MAX_NAME_LEN];    // 姓名
    float scores[MAX_SUBJECTS]; // 各科成绩
    float total;                // 总分
    float avg;                  // 平均分
} Student;

// 全局变量
Student students[MAX_STUDENTS];
char subjects[MAX_SUBJECTS][MAX_NAME_LEN];
int student_count = 0;
int subject_count = 0;
char filename[256] = "grades.dat"; // 默认文件名

// 函数声明
void init_ui();
void main_menu();
void input_student();
void modify_student();
void sort_students();
void save_data();
void load_data();
void display_all();
int find_student_by_id(const char* id);
void calculate_total_avg(Student* s);
void clear_input_buffer();
int get_int_input(int min, int max, const char* prompt);
float get_float_input(float min, float max, const char* prompt);

// 初始化界面
void init_ui() {
    initscr();              // 初始化Curses   
    setlocale(LC_ALL, "");  // 启用本地化，支持系统默认字符集（含中文）
    cbreak();               // 禁用行缓冲
    noecho();               // 禁用输入回显
    keypad(stdscr, TRUE);   // 启用特殊按键
    curs_set(1);            // 显示光标
    start_color();          // 启用颜色
    init_pair(1, COLOR_CYAN, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_RED, COLOR_BLACK);
}

// 主菜单
void main_menu() {
    int choice = 0;
    const char* menu_items[] = {
        "1. 输入学生成绩",
        "2. 修改学生成绩",
        "3. 排序学生成绩",
        "4. 显示所有成绩",
        "5. 保存数据",
        "6. 导入数据",
        "7. 退出"
    };
    int item_count = sizeof(menu_items) / sizeof(menu_items[0]);

    while (1) {
        clear();
        attron(COLOR_PAIR(1) | A_BOLD);
        mvprintw(2, (COLS - 20) / 2, "班级成绩管理系统");
        attroff(COLOR_PAIR(1) | A_BOLD);

        // 绘制菜单
        // 
        // 获取菜单最大列数
        int menu_max_col_num = strlen(menu_items[0]);
        for (int i = 0; i < item_count; i++) {
            int t = strlen(menu_items[i]);
            if (t > menu_max_col_num) menu_max_col_num = t;
        }

        for (int i = 0; i < item_count; i++) {
            int y = 5 + i;
            //int x = (COLS - strlen(menu_items[i])) / 2;
            int x = (COLS - menu_max_col_num) / 2;

            if (i == choice) {
                attron(A_REVERSE);
                mvprintw(y, x, "%s", menu_items[i]);
                attroff(A_REVERSE);
            }
            else {
                mvprintw(y, x, "%s", menu_items[i]);
            }
        }

        mvprintw(LINES - 2, 2, "使用上下箭头选择，回车确认");
        refresh();

        int key = getch();
        switch (key) {
        case KEY_UP:
            choice = (choice - 1 + item_count) % item_count;
            break;
        case KEY_DOWN:
            choice = (choice + 1) % item_count;
            break;
        case 10:  // 回车键
            clear();
            switch (choice) {
            case 0: input_student();    break;
            case 1: modify_student();   break;
            case 2: sort_students();    break;
            case 3: display_all();      break;
            case 4: save_data();        break;
            case 5: load_data();        break;
            case 6:
                endwin();  // 关闭Curses
                exit(0);
            }
            mvprintw(LINES - 2, 2, "按任意键返回主菜单...");
            getch();
            break;
        }
    }
}

// 输入学生信息
void input_student() {
    if (student_count >= MAX_STUDENTS) {
        mvprintw(5, 5, "学生数量已达上限！");
        return;
    }

    Student s;
    char temp[50];
    
    // 输入学号
    mvprintw(5, 5, "请输入学号 (最多%d个字符): ", MAX_ID_LEN - 1);
    echo();
    getnstr(temp, MAX_ID_LEN - 1);   
    noecho();

    if (find_student_by_id(temp) != -1) {
        mvprintw(7, 5, "该学号已存在！");
        return;
    }
    strcpy(s.id, temp);

    // 输入姓名
    //wchar_t wname[MAX_NAME_LEN];
    mvprintw(6, 5, "请输入姓名 (最多%d个字符): ", MAX_NAME_LEN - 1);
    echo();
    getnstr(s.name, MAX_NAME_LEN - 1);
    // 使用宽字符输入函数，支持多字节字符
    //if (wgetnstr(stdscr, wname, MAX_NAME_LEN - 1) == OK) {
    //    // 转换宽字符到多字节，存储到结构体
    //    wcstombs(s.name, wname, MAX_NAME_LEN);
    //}
    noecho();

    // 若没有科目，先设置科目
    if (subject_count == 0) {
        mvprintw(8, 5, "请设置科目数量 (1-%d): ", MAX_SUBJECTS);
        subject_count = get_int_input(1, MAX_SUBJECTS, "");

        for (int i = 0; i < subject_count; i++) {
            mvprintw(9 + i, 5, "请输入第%d个科目名称: ", i + 1);
            echo();
            getnstr(subjects[i], MAX_NAME_LEN - 1);
            noecho();
        }
    }

    // 输入各科成绩
    for (int i = 0; i < subject_count; i++) {
        char prompt[50];
        sprintf(prompt, "请输入%s的%s成绩: ", s.name, subjects[i]);
        s.scores[i] = get_float_input(0, 100, prompt);
    }

    // 计算总分和平均分
    calculate_total_avg(&s);

    // 添加到数组
    students[student_count++] = s;
    mvprintw(10 + subject_count, 5, "学生信息添加成功！");
}

// 修改学生成绩
void modify_student() {
    if (student_count == 0) {
        mvprintw(5, 5, "没有学生信息可修改！");
        return;
    }

    char id[MAX_ID_LEN];
    mvprintw(5, 5, "请输入要修改的学生学号: ");
    echo();
    getnstr(id, MAX_ID_LEN - 1);
    noecho();

    int idx = find_student_by_id(id);
    if (idx == -1) {
        mvprintw(7, 5, "未找到该学生！");
        return;
    }

    Student* s = &students[idx];
    mvprintw(7, 5, "找到学生: %s  %s", s->id, s->name);

    // 显示当前成绩
    for (int i = 0; i < subject_count; i++) {
        mvprintw(9 + i, 5, "%s: %.1f", subjects[i], s->scores[i]);
    }
    mvprintw(25, 5, "按asc键结束修改");
    do {
        // 选择要修改的科目
        mvprintw(10 + subject_count, 5, "请选择要修改的科目 (1-%d): ", subject_count);
        int subj = get_int_input(1, subject_count, "") - 1;

        // 输入新成绩
        char prompt[50];
        sprintf(prompt, "请输入新的%s成绩: ", subjects[subj]);
        s->scores[subj] = get_float_input(0, 100, prompt);
    } while ( 0 /*getchar()!=27*/); // 按esc结束修改
    refresh();
    // 重新计算总分和平均分
    calculate_total_avg(s);
    mvprintw(12 + subject_count, 5, "成绩修改成功！");
}

// 排序学生成绩
void sort_students() {
    if (student_count <= 1) {
        mvprintw(5, 5, "学生数量不足，无需排序！");
        return;
    }

    // 选择排序方式
    mvprintw(5, 5, "请选择排序方式:");
    mvprintw(6, 5, "1. 按总分排序");
    mvprintw(7, 5, "2. 按平均分排序");
    for (int i = 0; i < subject_count; i++) {
        mvprintw(8 + i, 5, "%d. 按%s排序", i + 3, subjects[i]);
    }

    int sort_by = get_int_input(1, 2 + subject_count, "请选择: ");

    // 选择排序顺序
    mvprintw(10 + subject_count, 5, "请选择排序顺序:");
    mvprintw(11 + subject_count, 5, "1. 从高到低");
    mvprintw(12 + subject_count, 5, "2. 从低到高");
    int order = get_int_input(1, 2, "请选择: ");
    int ascending = (order == 2);

    // 执行排序 (冒泡排序)
    for (int i = 0; i < student_count - 1; i++) {
        for (int j = 0; j < student_count - i - 1; j++) {
            float val1, val2;

            // 根据选择获取比较值
            if (sort_by == 1) {
                val1 = students[j].total;
                val2 = students[j + 1].total;
            }
            else if (sort_by == 2) {
                val1 = students[j].avg;
                val2 = students[j + 1].avg;
            }
            else {
                int subj_idx = sort_by - 3;
                val1 = students[j].scores[subj_idx];
                val2 = students[j + 1].scores[subj_idx];
            }

            // 根据排序顺序决定是否交换
            if ((ascending && val1 > val2) || (!ascending && val1 < val2)) {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    mvprintw(14 + subject_count, 5, "排序完成！");
    display_all();  // 显示排序结果
}

// 显示所有学生成绩
void display_all() {
    if (student_count == 0) {
        mvprintw(5, 5, "没有学生信息可显示！");
        return;
    }

    // 计算列宽
    int col1 = 10;  // 学号列宽
    int col2 = 15;  // 姓名列宽
    int col3 = 10;  // 成绩列宽

    // 绘制表头
    int x = 2;
    mvprintw(3, x, "学号");
    x += col1;
    mvprintw(3, x, "姓名");
    x += col2;

    for (int i = 0; i < subject_count; i++) {
        mvprintw(3, x, "%s", subjects[i]);
        x += col3;
    }

    mvprintw(3, x, "总分");
    x += col3;
    mvprintw(3, x, "平均分");

    // 绘制分隔线
    x = 2;
    mvprintw(4, x, "----------");
    x += col1;
    mvprintw(4, x, "---------------");
    x += col2;

    for (int i = 0; i < subject_count + 2; i++) {
        mvprintw(4, x, "----------");
        x += col3;
    }

    // 绘制学生数据
    for (int i = 0; i < student_count; i++) {
        x = 2;
        int y = 5 + i;
        if (y >= LINES - 2) break;  // 防止超出屏幕

        mvprintw(y, x, "%s", students[i].id);
        x += col1;
        mvprintw(y, x, "%s", students[i].name);
        x += col2;

        for (int j = 0; j < subject_count; j++) {
            mvprintw(y, x, "%.1f", students[i].scores[j]);
            x += col3;
        }

        mvprintw(y, x, "%.1f", students[i].total);
        x += col3;
        mvprintw(y, x, "%.1f", students[i].avg);
    }

    if (student_count >= LINES - 7) {
        mvprintw(LINES - 3, 2, "内容过多，仅显示部分学生...");
    }
}

//save
//void save();
int  save_csv(char* filename) {

    char file[120];
    sprintf(file, "%s.csv", filename);

    FILE* fp = fopen(file, "w");
    if (!fp) {
         return -1;
    }

    // 写入科目信息
    fprintf(fp,"# 科目数:%d.\n",subject_count);
    // 写入学生数量
    fprintf(fp, "# 学生数量:%d\n", student_count);
    
    //写入 表头：序号6、学号16、姓名10、个科目8，总分10，平均分8
    fprintf(fp,"# 序号,学号,姓名");
    int i=0;
    for ( i = 0; i < subject_count ; i++) {
        fprintf(fp,  "%s,",subjects[i]);
    }
    fprintf(fp,"总分,平均分\n");

    //写入学生数量和信息  
   
    for (int i = 0; i < student_count; i++) {
        fprintf(fp,"%d,%s,%s,", i,students[i].id,students[i].name);
        int j = 0;
        for (j = 0; j < subject_count-1; j++) {
            fprintf(fp,"%.2f,",students[i].scores[j]);
        }
        fprintf(fp, "%.2f\n",students[i].scores[j]);
    }

    fclose(fp);

    return 0;
}


// 保存数据到文件
void save_data() {
    if (student_count == 0) {
        mvprintw(5, 5, "没有数据可保存！");
        return;
    }

    mvprintw(5, 5, "请输入保存文件名 (默认: %s): ", filename);
    echo();
    char temp[256];
    getnstr(temp, 255);
    noecho();

    if (strlen(temp) > 0) {
        strcpy(filename, temp);
    }

    FILE* fp = fopen(filename, "wb");
    if (!fp) {
        mvprintw(7, 5, "保存文件失败！");
        return;
    }

    // 写入科目信息
    fwrite(&subject_count, sizeof(int), 1, fp);
    for (int i = 0; i < subject_count; i++) {
        fwrite(subjects[i], sizeof(char), MAX_NAME_LEN, fp);
    }

    // 写入学生数量和信息
    fwrite(&student_count, sizeof(int), 1, fp);
    for (int i = 0; i < student_count; i++) {
        fwrite(&students[i], sizeof(Student), 1, fp);
    }

    fclose(fp);

    // 保存一份csv格式的成绩文件
    save_csv(filename);

    mvprintw(7, 5, "数据已成功保存到 %s", filename);
       
}

// 从文件导入数据
void load_data() {
    mvprintw(5, 5, "请输入导入文件名 (默认: %s): ", filename);
    echo();
    char temp[256];
    getnstr(temp, 255);
    noecho();

    if (strlen(temp) > 0) {
        strcpy(filename, temp);
    }

    FILE* fp = fopen(filename, "rb");
    if (!fp) {
        mvprintw(7, 5, "打开文件失败！");
        return;
    }

    // 清空现有数据
    student_count = 0;
    subject_count = 0;

    // 读取科目信息
    fread(&subject_count, sizeof(int), 1, fp);
    if (subject_count < 0 || subject_count > MAX_SUBJECTS) {
        mvprintw(7, 5, "文件格式错误！");
        fclose(fp);
        return;
    }

    for (int i = 0; i < subject_count; i++) {
        fread(subjects[i], sizeof(char), MAX_NAME_LEN, fp);
    }

    // 读取学生信息
    fread(&student_count, sizeof(int), 1, fp);
    if (student_count < 0 || student_count > MAX_STUDENTS) {
        mvprintw(7, 5, "文件格式错误！");
        fclose(fp);
        return;
    }

    for (int i = 0; i < student_count; i++) {
        fread(&students[i], sizeof(Student), 1, fp);
    }

    fclose(fp);
    mvprintw(7, 5, "数据已成功从 %s 导入", filename);
    mvprintw(8, 5, "共导入 %d 名学生，%d 门科目", student_count, subject_count);
}

// 根据学号查找学生
int find_student_by_id(const char* id) {
    for (int i = 0; i < student_count; i++) {
        if (strcmp(students[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

// 计算总分和平均分
void calculate_total_avg(Student* s) {
    s->total = 0;
    for (int i = 0; i < subject_count; i++) {
        s->total += s->scores[i];
    }
    s->avg = s->total / subject_count;
}

// 清空输入缓冲区
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// 获取整数输入（带范围检查）
int get_int_input(int min, int max, const char* prompt) {
    int value;
    char input[20];
    int valid = 0;

    while (!valid) {
        if (strlen(prompt) > 0) {
            printw("%s", prompt);
            refresh();
        }

        echo();
        getnstr(input, 19);
        noecho();

        if (sscanf(input, "%d", &value) == 1) {
            if (value >= min && value <= max) {
                valid = 1;
            }
            else {
                printw("请输入%d到%d之间的数字！\n", min, max);
            }
        }
        else {
            printw("输入无效，请输入一个整数！\n");
        }
    }

    return value;
}

// 获取浮点数输入（带范围检查）
float get_float_input(float min, float max, const char* prompt) {
    float value;
    char input[20];
    int valid = 0;

    while (!valid) {
        if (strlen(prompt) > 0) {
            printw("%s", prompt);
            refresh();
        }

        echo();
        getnstr(input, 19);
        noecho();

        if (sscanf(input, "%f", &value) == 1) {
            if (value >= min && value <= max) {
                valid = 1;
            }
            else {
                printw("请输入%.1f到%.1f之间的数字！\n", min, max);
            }
        }
        else {
            printw("输入无效，请输入一个数字！\n");
        }
    }

    return value;
}

int main() {
    // 初始化界面
    init_ui();   

    // 显示欢迎信息
    clear();
   
    attron(COLOR_PAIR(2) | A_BOLD);
    mvprintw(LINES / 2, (COLS - 24) / 2, "欢迎使用班级成绩管理系统");
    attroff(COLOR_PAIR(2) | A_BOLD);
    mvprintw(LINES / 2 + 2, (COLS - 30) / 2, "按任意键进入系统...");
    refresh();
    getch();

    // 进入主菜单
    main_menu();

    // 清理
    endwin();
    return 0;
}


