# 动态通讯录系统（M3）

C 语言练手项目：用动态数组管理联系人，练 `malloc/realloc/free`、指针与结构体、ASan 验证。

## 功能

- 添加联系人：姓名 + 11 位手机号（全数字校验）
- 删除：按下标，或按姓名/手机号
- 动态扩容：容量满时 `realloc` 翻倍，失败回滚
- 退出时 `destroy` 释放堆内存并置空指针

## 编译运行

- VS 2022/2026：打开 `day20261208.slnx`，x64 Debug，直接运行
- 命令行：`cl /utf-8 /W4 源.c`
- 菜单：`1` 添加、`2` 删除、`0` 退出

## 数据结构

- `Contact`：`name[20]`、`phone[20]`
- `ContactBook`：`Contact* data`、`count`、`cap`
- 堆上一块连续的 `Contact` 数组；`cap` 是容量，`count` 是已用数量

## ASan 验证

- 项目属性 → C/C++ → 常规 → 启用 AddressSanitizer（`/fsanitize=address`）
- 越界测试：`p[4] = 1` → `heap-buffer-overflow`，shadow `[fa]/fd`，exit 1
- 通讯录主流程（添加 3 个 → 删除 1 个 → destroy）无报错，exit 0
- 详细记录见 `docs/asan-report.md`

## 已知问题 / 下一步

- 手机号固定 11 位；后续可放宽到 7–11
- `clean_input` 已无调用，待删
- 警告等级：`Debug|x64` 已 `/W4`；`Release|x64` 仍 `/W3`（验收用 Debug|x64，不影响）
- W3：文件保存/加载（`fopen/fread/fwrite`），ASan 泄漏检查

## 目录

- `源.c`：主程序
- `day20261208.slnx` / `.vcxproj`：VS 工程
- `docs/asan-report.md`：ASan 首份报告
