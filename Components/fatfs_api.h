//
// Created by angcyo on 2026-12-30 周三.
//

#ifndef FATFS_API_H
#define FATFS_API_H

/**
 * 挂载指定逻辑盘的 FatFs 文件系统
 * @param mount       盘符, 例如 "0:" "1:"
 * @param auto_format 没有文件系统时是否格式化 (会清除数据)
 */
extern result_t fatFs_init(const TCHAR *mount, bool auto_format);

#endif //FATFS_API_H
