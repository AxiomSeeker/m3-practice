# ASan 首份报告（2026-12-11 起，12-15 补）

## 配置

- VS 2022/2026：项目属性 → C/C++ → 常规 → 启用 AddressSanitizer = 是（`/fsanitize=address`）
- 组件：C++ AddressSanitizer
- 平台：x64 Debug；警告等级当前 `/W3`（下一步 `/W4`）

## 越界测试

```c
int* p = malloc(4 * sizeof(int));
p[4] = 1;      // 越界
free(p);
```

- 输出：`ERROR: AddressSanitizer: heap-buffer-overflow`，`WRITE of size 4`
- Shadow：`[fa]` 堆红区、`fd` 已释放区；进程 exit 1
- 结论：ASan 生效，能定位越界

## 通讯录 clean run

### 12.11 首跑（短号）
- 输入：lisi/123、wnagwu/15、zhangsan/102；按名字删 zhangsan；`0` 退出
- 结果：剩 lisi/wnagwu；无 ASan 报错；exit 0
- 说明：主流程（add/remove/destroy）无越界、use-after-free、double-free

### 12.15 复跑（11 位号，ASan 开着）
- 输入：lisi/11111111111、zhangsan/22222222222、wangwu/33333333333
- 过程：按名字删 wangwu；删 lisi；菜单输错“lisi”→ “输入个正常的”；删“1” → “没找到” → 正常回环
- 结果：剩 zhangsan；无 ASan 报错；exit 0
- 结论：11 位校验 + 主流程 clean

## 本轮修的问题

- 手机号 `sscanf("%d")` 会溢出 `int` → `strspn` 全数字 + 11 位
- `sub` case 1 的 `&&` → `||`；`sscanf` 缺 `&` → `&index`
- `sub` 的 `char c[10]` + `fgets(c, 20)` 栈溢出 → `c[20]`
- `really_sub` 的错位交换 → `data[i] = data[i + 1]`
- `add` 扩容失败时回滚 `cap`

## 泄漏（12.13 补测）

- Windows 的 ASan 不做 LSan（`detect_leaks` 不生效）；泄漏用 `_CrtDumpMemoryLeaks`（Debug CRT）
- 实测：注释 `destroy` → 运行 → Output：
  - `Detected memory leaks!`
  - `源.c(22) : {88} normal block at ... 40 bytes long.`（`sizeof(contact)`，data `31 31 31 00` = “111”）
- 恢复 `destroy` 后再跑，无泄漏
- 注意：ASan 开着时 CRT 调试堆看不到分配；做泄漏测试要先关 `/fsanitize=address`。两者分工：ASan 抓越界/UAF/double-free，CRT 调试堆抓泄漏
- 关键三件：`#define _CRTDBG_MAP_ALLOC`（放 include 前）＋ `_CrtDumpMemoryLeaks()` ＋ 报告模式（`_CRTDBG_MODE_DEBUG` 进 Output；`_CRTDBG_MODE_FILE` + `_CRTDBG_FILE_STDERR` 进控制台）

## 结论

ASan 已接入；越界能抓，通讯录主流程 clean（12.15 用 11 位号复跑，ASan 开着）。泄漏用 CRT 调试堆定位到 `book.data` 那块；ASan 与 CRT 调试堆分工，不混用。W3 继续文件 IO。
