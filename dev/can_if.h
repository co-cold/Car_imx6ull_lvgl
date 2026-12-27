/*
 * can_if.h — 程序内自举 SocketCAN 接口（不再依赖外部 ip link 脚本）
 */
#ifndef CAN_IF_H
#define CAN_IF_H

/* 返回 1=接口已 UP，0=未 UP/不存在，-1=查询失败 */
int can_if_is_up(const char *ifname);

/* 确保接口已 UP：若DOWN则配置 bitrate 并 up；成功返回 0，失败 -1 */
int can_if_ensure_up(const char *ifname, int bitrate);

/* 发送一帧标准 CAN 数据帧（11bit ID），成功返回 0，失败 -1 */
int can_if_send(const char *ifname, unsigned int can_id, const unsigned char *data, unsigned char len);

#endif /* CAN_IF_H */
