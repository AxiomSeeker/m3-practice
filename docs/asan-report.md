# ASan 首份报告（2026-12-11）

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

- 输入：lisi/123、wnagwu/15、zhangsan/102；按名字删 zhangsan；`0` 退出
- 结果：剩 lisi/wnagwu；无 ASan 报错；exit 0
- 说明：主流程（add/remove/destroy）无越界、use-after-free、double-free
- 备注：这次跑的时候手机号还是“全数字即可”；12.12 已加 11 位长度校验，需用 11 位号重跑一遍

## 本轮修的问题

- 手机号 `sscanf("%d")` 会溢出 `int` → `strspn` 全数字 + 11 位
- `sub` case 1 的 `&&` → `||`；`sscanf` 缺 `&` → `&index`
- `sub` 的 `char c[10]` + `fgets(c, 20)` 栈溢出 → `c[20]`
- `really_sub` 的错位交换 → `data[i] = data[i + 1]`
- `add` 扩容失败时回滚 `cap`

## 泄漏

- Windows 的 ASan 不做 LSan；泄漏用 `_CrtDumpMemoryLeaks`（Debug CRT）
- 下一步：注释掉 `destroy` 跑一次，确认能报 `book.data` 那块泄漏

## 结论

ASan 已接入；越界能抓，通讯录主流程 clean。W3 继续补文件 IO 与泄漏定位。
