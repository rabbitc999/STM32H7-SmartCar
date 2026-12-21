#ifndef _FF_FILE_H
#define _FF_FILE_H

#include <stdint.h>
#include "bsp_system.h"

#define FILE_LIST_MAX_COUNT    256
#define FATFS_PATH_LEN_MAX     256

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  描述FatFs状态的数据结构
 */
typedef enum __FatFsStatus_T
{
    FATFS_RET_OK = 0,
    FATFS_RET_ERROR_MALLOC = 1,
    FATFS_RET_ERROR_FATFS = 2,
    FATFS_RET_ERROR_PARAMETER = 3
} FatFsStatus_T;

/**
 * @brief  描述Fat文件Type的数据结构
 */
typedef enum __FatFileType_T
{
    FATFS_TYPE_FILE = 0,
    FATFS_TYPE_DIRECTORY = 1,
} FatFileType_T;

/**
 * @brief  描述FatFsDevice的数据结构
 */
typedef enum
{
    DEVICE_W25Q64 = 0, /* 对应 "0:" */
    DEVICE_SD = 1,     /* 对应 "1:" */
    DEVICE_MAX
} FatFsDevice_T;

/**
 * @brief  描述FatFs文件信息的数据结构
 */
typedef struct __FatFsFileInfo_T
{
    char *Name;         /* 文件名 */
    char *fullPath;     /* 完整路径 */
    char *extension;    /* 后缀名 */
    FatFileType_T type; /* 文件类型 */
    uint32_t size;      /* 文件大小 */
} FatFsFileInfo_T;

/**
 * @brief  描述FatFs文件List的数据结构
 */
typedef struct __FatFsList_T
{
    FatFsFileInfo_T *files; /* 文件数组 */
    uint16_t count;         /* 文件数量 */
} FatFsFileList_T;

/**
 * @brief  描述FatFsProgress信息的数据结构
 */
typedef struct __FatFsCopyProgressInfo_T
{
    uint32_t totalSize;                       /* 总字节数 */
    uint32_t copiedSize;                      /* 已复制的字节数 */
    uint32_t fileCount;                       /* 总文件数 */
    uint32_t filesCopied;                     /* 已复制的文件数 */
    uint32_t fileCurrentTotalSize;            /* 当前文件的总字节数 */
    uint32_t fileCurrentCopiedSize;           /* 当前文件已复制的字节数 */
    char currentPath[FATFS_PATH_LEN_MAX + 1]; /* 当前正在复制的文件路径 */
    char *currentFile;                        /* 当前正在复制的文件名称（由currentPath通过指针偏移获取） */
    void (*callback)(struct __FatFsCopyProgressInfo_T *info);
} FatFsProgressInfo_T;

typedef void (*FatFsProgressCallback_T)(FatFsProgressInfo_T *info);

extern const char *g_FrTable[];
extern uint8_t g_FileMountFlag;

/**
 * @brief  初始化FatFS
 * @return 文件系统操作状态，0 表示成功
 */
FatFsStatus_T FatFS_Init(void);
/**
 * @brief  匹配FatFSWildcard
 * @param  pattern 匹配模式
 * @param  string 输入字符串
 * @return 返回状态码，0 表示成功
 */
uint8_t FatFS_WildcardMatch(const char *pattern, const char *string);
/**
 * @brief  释放文件List
 * @param  list 文件列表指针
 * @return 文件系统操作状态，0 表示成功
 */
FatFsStatus_T FatFS_FreeFileList(FatFsFileList_T *list);
/**
 * @brief  获取文件信息
 * @param  path 路径字符串
 * @param  fileInfo 文件信息指针
 * @return 文件系统操作状态，0 表示成功
 */
FatFsStatus_T FatFS_GetFileInfo(const char *path, FatFsFileInfo_T *fileInfo);
/**
 * @brief  获取文件List
 * @param  path 路径字符串
 * @param  pattern 匹配模式
 * @param  list 文件列表指针
 * @param  needClear needClear 整数参数
 * @return 文件系统操作状态，0 表示成功
 */
FatFsStatus_T FatFS_GetFileList(const char *path, const char *pattern, FatFsFileList_T *list, uint8_t needClear);
/**
 * @brief  获取ListBy扩展名
 * @param  path 路径字符串
 * @param  extension 扩展名字符串
 * @param  list 文件列表指针
 * @param  needClear needClear 整数参数
 * @return 文件系统操作状态，0 表示成功
 */
FatFsStatus_T FatFS_GetListByExtension(const char *path, const char *extension, FatFsFileList_T *list, uint8_t needClear);
/**
 * @brief  创建目录
 * @param  dirPath dirPath 字符串指针
 * @return 文件系统操作状态，0 表示成功
 */
FatFsStatus_T FatFS_CreateDirectory(const char *dirPath);
/**
 * @brief  删除目录
 * @param  dirPath dirPath 字符串指针
 * @return 文件系统操作状态，0 表示成功
 */
FatFsStatus_T FatFS_DeleteDirectory(const char *dirPath);
/**
 * @brief  删除文件
 * @param  path 路径字符串
 * @return 文件系统操作状态，0 表示成功
 */
FatFsStatus_T FatFS_DeleteFile(const char *path);
/**
 * @brief  获取文件大小
 * @param  path 路径字符串
 * @return 返回状态码，0 表示成功
 */
uint32_t FatFS_GetFileSize(const char *path);
/**
 * @brief  获取文件名称
 * @param  path 路径字符串
 * @param  Name 名称输出指针
 * @return 文件系统操作状态，0 表示成功
 */
FatFsStatus_T FatFS_GetFileName(const char *path, const char **Name);
/**
 * @brief  获取扩展名
 * @param  path 路径字符串
 * @param  extension 扩展名字符串
 * @return 文件系统操作状态，0 表示成功
 */
FatFsStatus_T FatFS_GetExtension(const char *path, const char **extension);
/**
 * @brief  显示信息
 * @return 无返回值
 */
void FatFS_ShowInfo(void);

/**
 * @brief  读取文件
 * @param  fileName 文件名
 * @param  buffer 数据缓冲区
 * @param  size 元素个数或缓冲区大小
 * @return 返回状态码，0 表示成功
 */
uint32_t FatFS_ReadFile(const char *fileName, uint8_t *buffer, uint32_t size);
/**
 * @brief  写入文件
 * @param  fileName 文件名
 * @param  buffer 数据缓冲区
 * @param  size 元素个数或缓冲区大小
 * @return 返回状态码，0 表示成功
 */
uint32_t FatFS_WriteFile(const char *fileName, uint8_t *buffer, uint32_t size);
/**
 * @brief  追加文件
 * @param  filePath 文件路径
 * @param  buffer 数据缓冲区
 * @param  size 元素个数或缓冲区大小
 * @return 返回状态码，0 表示成功
 */
uint32_t FatFS_AppendFile(const char *filePath, uint8_t *buffer, uint32_t size);
/**
 * @brief  读取文件All
 * @param  source 数据源
 * @param  fileName 文件名
 * @param  buffer 数据缓冲区
 * @return 返回状态码，0 表示成功
 */
uint32_t FatFS_ReadFileAll(MemorySource_T source, const char *fileName, uint8_t **buffer);
/**
 * @brief  读取文件AtOffset
 * @param  fileName 文件名
 * @param  buffer 数据缓冲区
 * @param  size 元素个数或缓冲区大小
 * @param  offset 偏移地址
 * @return 返回状态码，0 表示成功
 */
uint32_t FatFS_ReadFileAtOffset(const char *fileName, uint8_t *buffer, uint32_t size, uint32_t offset);
/**
 * @brief  写入文件AtOffset
 * @param  fileName 文件名
 * @param  buffer 数据缓冲区
 * @param  size 元素个数或缓冲区大小
 * @param  offset 偏移地址
 * @return 返回状态码，0 表示成功
 */
uint32_t FatFS_WriteFileAtOffset(const char *fileName, uint8_t *buffer, uint32_t size, uint32_t offset);

typedef unsigned short WCHAR_T;

/**
 * @brief  UTF16ToGB2312处理
 * @param  utf16_str UTF-16 字符串
 * @param  local_buf 本地编码缓冲区
 * @param  buf_size 缓冲区大小
 * @return 返回状态码，0 表示成功
 */
int UTF16_To_GB2312(const WCHAR_T *utf16_str, char *local_buf, int buf_size);
/**
 * @brief  GB2312ToUTF16处理
 * @param  local_str 本地编码字符串
 * @param  utf16_buf UTF-16 缓冲区
 * @param  buf_size 缓冲区大小
 * @return 返回状态码，0 表示成功
 */
int GB2312_To_UTF16(const char *local_str, WCHAR_T *utf16_buf, int buf_size);
/**
 * @brief  UTF8ToUTF16处理
 * @param  utf8 UTF-8 字符串
 * @param  utf16 UTF-16 字符串
 * @param  max_len 最大长度
 * @return 返回状态码，0 表示成功
 */
int UTF8_To_UTF16(const char *utf8, WCHAR_T *utf16, int max_len);
/**
 * @brief  UTF16ToUTF8处理
 * @param  utf16 UTF-16 字符串
 * @param  utf8 UTF-8 字符串
 * @param  max_len 最大长度
 * @return 返回状态码，0 表示成功
 */
int UTF16_To_UTF8(const WCHAR_T *utf16, char *utf8, int max_len);
/**
 * @brief  UTF8ToGB2312处理
 * @param  utf8_str utf8_str 字符串指针
 * @param  local_buf 本地编码缓冲区
 * @param  buf_size 缓冲区大小
 * @return 返回状态码，0 表示成功
 */
int UTF8_To_GB2312(const char *utf8_str, char *local_buf, int buf_size);
/**
 * @brief  GB2312ToUTF8处理
 * @param  local_str 本地编码字符串
 * @param  utf8_buf UTF-8 缓冲区
 * @param  buf_size 缓冲区大小
 * @return 返回状态码，0 表示成功
 */
int GB2312_To_UTF8(const char *local_str, char *utf8_buf, int buf_size);


#ifdef __cplusplus
}
#endif

#endif
