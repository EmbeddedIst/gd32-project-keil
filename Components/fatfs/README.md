# FatFs

Flash FatFs File System.

## Flash 操作

### 注意

```c
#define FF_USE_LFN		2    ✅
#define FF_MAX_LFN		255

#define FF_LFN_UNICODE  2     // API 使用 UTF-8 ✅
#define FF_LFN_BUF      765   // FILINFO.fname 按字节计，中文需要更大 ✅
```

## `栈区`内存配置

`Firmware\CMSIS\GD\GD32H7xx\Source\ARM\startup_gd32h7xx.s`

```c
Stack_Size      EQU     0x00001000  ; 4096 字节，即 4 KB
```

## SD 操作

```c
#define	_USE_LFN	2      ✅
#define	_MAX_LFN	255     

#define	_LFN_UNICODE	1   ✅

#define _VOLUMES	2
```
