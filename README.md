# 动态通讯录系统（M3）

C 语言练手项目：用动态数组管理联系人，练 `malloc/realloc/free`、指针与结构体、二进制文件读写（`fopen/fread/fwrite`）、ASan 验证。

## 功能

- 添加联系人：姓名 + 11 位手机号（全数字校验）
- 删除：按下标，或按姓名/手机号
- 动态扩容：容量满时 `realloc`，每次 `cap += 10`，失败回滚
- 二进制存档：退出（`0`）时 `save_bin` 写 `contacts.dat`；启动时 `load_bin` 读回
- `destroy`：分块释放（先 `data` 后 `book`），指针全部置 `NULL`

## 编译运行

- VS 2022/2026：打开 `day20261208.slnx`，x64 Debug，直接运行
- 命令行：`cl /utf-8 /W4 源.c`
- 菜单：`1` 添加、`2` 删除、`0` 退出；隐藏项 `99` 调 `check_test_data` 校验（不写盘）

## 数据结构

- `Contact`：`name[20]`、`phone[20]`（40 字节）
- `ContactBook* book`：`count`、`cap`、`contact* data`
- `book` 本体和 `data` 数组分别在堆上：`init` 两次 `malloc`（`sizeof(ContactBook)` 与 `cap * sizeof(contact)`），`destroy` 两次 `free`
- `cap` 是容量、`count` 是已用数量；**`count == cap` 合法**（扩容在 add 之前判断 `count >= cap`）

## 存档格式（`contacts.dat`，二进制，`wb`/`rb`）

```
[count: int 4B][cap: int 4B][contact × count]
```

- `load_bin` 读头后校验：两个 `fread` 返回值都为 1、`count <= cap`、`count >= 0`、`cap >= 1`
- 错误分支：`fopen` 失败 / 文件不足 4B（第一个 `fread` 失败）/ 文件不足 8B（“未知错误”）/ 头不合法（“格式可能不对”）/ `realloc` 失败 / 数据截断（“字段可能被截断”）；每个出口都 `fclose` 并把 `count = 0, cap = 1` 复位
- 边界验证过：空文件、截到 5B、截到 12B、头 `count=5,cap=1`、正常 2 条读回，都不崩、命中预期分支
- 注意：坏文件被拒后若按 `0` 退出，`save_bin` 会把空表写回覆盖 —— 测试前先备份

## ASan 验证

- 项目属性 → C/C++ → 常规 → 启用 AddressSanitizer（`/fsanitize=address`）
- 越界测试：`p[4] = 1` → `heap-buffer-overflow`，shadow `[fa]/fd`，exit 1
- 通讯录主流程（添加 → 删除 → destroy）无报错，exit 0
- 泄漏检测（12.15 补）：`_CRTDBG_MAP_ALLOC` + `_CrtDumpMemoryLeaks()`，输出 `Detected memory leaks! 源.c(22) {88} 40 bytes`；注意 ASan 开着时看不到（分配器被接管），要关 ASan 跑 CRT 检测
- 详细记录见 `docs/asan-report.md`

## 验收复测记录（12.27）

环境：Debug|x64，`/W4` 零警告。

| 项目 | 用例 | 结果 |
| --- | --- | --- |
| ASan 主流程 | 加 zzz/13900000001、llll/13900000002、wwwww/13900000003 → 删 1 条 → 0 退出 → 重开读回 | 无 AddressSanitizer 报告，exit 0，读回/删除正常 |
| CRT 泄漏检测 | 同流程（关 ASan，`_CRTDBG_MAP_ALLOC` + `_CrtSetDbgFlag` 开启 `_CRTDBG_LEAK_CHECK_DF`） | 输出窗口无 `Detected memory leaks!` |
| 空表启动 | 无/空 `contacts.dat` → 启动 → 0 退出 | 正常，存档 8 字节（count=0, cap=1） |
| 存读一致 | 3 条 → 存（128 B）→ 重开读回 3 条 | 一致 |
| 删除后存读 | 删 1 条 → 0 存（88 B）→ 重开读回 2 条 | 一致 |
| 坏存档 | 空文件 / 截 5B / 截 12B / 头 count=5,cap=1（12.18） | 命中对应错误分支，不崩 |

结论：**ASan clean（exit 0）；CRT 无泄漏报告**；六条验收自查全过（12.26，含函数改名）。

## 已知问题 / 下一步

- 手机号固定 11 位；后续可放宽到 7–11
- 存档无版本号/魔数：结构体加字段（如 age/address）后 `sizeof(contact)` 改变，旧 `contacts.dat` 不再兼容 → 删旧文件重建（或加版本头）
- 错误提示文案待统一
- 警告等级：`Debug|x64` 已 `/W4`；`Release|x64` 仍 `/W3`（验收用 Debug|x64，不影响）
- W4 已完成：编译四阶段（`.i/.s/.o`）、sizeof/padding 手算、成员顺序压缩（24→16）、多文件＋头文件保护（12.20–12.23）
- 下一步：12.30 思修 → 1.4–1.6 期末 → 2027.01 寒假 C++ 入门（M4）

## 目录

- `源.c`：主程序
- `day20261208.slnx` / `.vcxproj`：VS 工程
- `docs/asan-report.md`：ASan 报告
- `contacts.dat`：运行时生成的存档（已 gitignore）
