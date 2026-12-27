/*
 * can_if.c — 程序内拉起 SocketCAN 接口
 *
 * 背景：i.MX6ULL 上电后 can0 默认 DOWN；此前靠 boot_live.sh 手动 ip link。
 * 现在由程序自己完成（obd2_drv_init / lvgl_demo 启动时调用），
 * 开机自启只需要启动 lvgl_demo 一个可执行文件。
 */
#include "can_if.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <string.h>

int can_if_is_up(const char *ifname)
{
    int fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (fd < 0) return -1;

    struct ifreq ifr;
    memset(&ifr, 0, sizeof(ifr));
    strncpy(ifr.ifr_name, ifname, IFNAMSIZ - 1);
    if (ioctl(fd, SIOCGIFFLAGS, &ifr) < 0) {
        close(fd);
        return 0;   /* 接口不存在 */
    }
    close(fd);
    return (ifr.ifr_flags & IFF_UP) ? 1 : 0;
}

int can_if_ensure_up(const char *ifname, int bitrate)
{
    if (!ifname) return -1;
    if (can_if_is_up(ifname) == 1) return 0;

    /* 优先用系统 ip 命令（busybox / iproute2 都支持）；未找到 ip 时尝试 sbin 路径 */
    char cmd[256];
    snprintf(cmd, sizeof(cmd),
             "IP=$(command -v ip 2>/dev/null); "
             "[ -n \"$IP\" ] || IP=/sbin/ip; "
             "$IP link set %s down 2>/dev/null; "
             "$IP link set %s type can bitrate %d 2>/dev/null; "
             "$IP link set %s up 2>/dev/null",
             ifname, ifname, bitrate, ifname);
    int rc = system(cmd);
    (void)rc;
    usleep(120000);

    if (can_if_is_up(ifname) == 1) {
        printf("[can_if] %s UP @ %d bps\n", ifname, bitrate);
        return 0;
    }
    fprintf(stderr, "[can_if] failed to bring up %s\n", ifname);
    return -1;
}

int can_if_send(const char *ifname, unsigned int can_id, const unsigned char *data, unsigned char len)
{
    if (!ifname || !data || len == 0 || len > 8) return -1;
    int fd = socket(PF_CAN, SOCK_RAW, CAN_RAW);
    if (fd < 0) { perror("[can_if] socket"); return -1; }
    struct ifreq ifr;
    memset(&ifr, 0, sizeof(ifr));
    strncpy(ifr.ifr_name, ifname, IFNAMSIZ - 1);
    if (ioctl(fd, SIOCGIFINDEX, &ifr) < 0) {
        perror("[can_if] SIOCGIFINDEX"); close(fd); return -1;
    }
    struct sockaddr_can addr;
    memset(&addr, 0, sizeof(addr));
    addr.can_family  = AF_CAN;
    addr.can_ifindex = ifr.ifr_ifindex;
    if (bind(fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("[can_if] bind"); close(fd); return -1;
    }
    struct can_frame f;
    memset(&f, 0, sizeof(f));
    f.can_id  = can_id & CAN_SFF_MASK;
    f.can_dlc = len;
    memcpy(f.data, data, len);
    ssize_t n = write(fd, &f, sizeof(f));
    close(fd);
    return (n == (ssize_t)sizeof(f)) ? 0 : -1;
}
