/*
 * ip.h
 *
 *  Created on: Jul 6, 2026
 *      Author: hcuym
 */

#ifndef SRC_MIDDLE_MICROPS_IP_H_
#define SRC_MIDDLE_MICROPS_IP_H_

#define IP_VERSION_IPV4		(4)

#define IP_HDR_SIZE_MIN		(20)
#define IP_HDR_SIZE_MAX		(60)

//#define IP_TOTAL_SIZE_MAX	(UINT16_MAX)							// maximum value of uint16
#define IP_TOTAL_SIZE_MAX	(1400)									// とりあえず1400にする
#define IP_PAYLOAD_SIZE_MAX	(IP_TOTAL_SIZE_MAX - IP_HDR_SIZE_MIN)	// maximum value of uint16

#define IP_ADDR_LEN			(4)
#define IP_ADDR_STR_LEN		(16)

#define IP_ENDP_STR_LEN		(IP_ADDR_STR_LEN + 6)

#define IP_PROTOCOL_ICMP	(1)
#define IP_PROTOCOL_TCP		(6)
#define IP_PROTOCOL_UDP		(17)

#define IP_ENDP_DYNAMIC_PORT_MIN	(49152)
#define IP_ENDP_DYNAMIC_PORT_MAX	(65535)

struct net_device;	/* forward declaration */

typedef uint32_t ip_addr_t;

// エンドポイント構造体
// 通信の両端のエンドポイントは、インターネット層のアドレスとどらんすぽー塗装のポートで決定する
typedef struct {
	ip_addr_t addr;
	uint16_t port;
} ip_endp_t;

struct ip_hdr {
	uint8_t vhl;		// IPバージョンとヘッダ長の2つのフィールドをまとめる
	uint8_t tos;		// フラグとフラグメントオフセットの2つのフィールドをまとめる
	uint16_t total;		// 
	uint16_t id;
	uint16_t offset;
	uint8_t ttl;
	uint8_t protocol;
	uint16_t sum;
	ip_addr_t src;
	ip_addr_t dst;
};

struct ip_iface;
typedef void (*ip_protocol_handler_t)(const struct ip_hdr *iphdr, const uint8_t *data, size_t len, struct ip_iface *iface);

extern const ip_addr_t IP_ADDR_ANY;
extern const ip_addr_t IP_ADDR_BROADCAST;

extern osStatus ip_addr_pton(const char *p, ip_addr_t *n);
extern char *ip_addr_ntop(ip_addr_t n, char *p, size_t size);
extern osStatus ip_endp_pton(const char *p, ip_endp_t *n);
extern char *ip_endp_ntop(ip_endp_t n, char *p, size_t size);

extern osStatus ip_init(void);
extern struct ip_iface *ip_iface_alloc(const char *unicast, const char *netmask);
extern osStatus ip_iface_register(struct net_device *dev, struct ip_iface *iface);
extern struct ip_iface *ip_iface_select(ip_addr_t addr);
extern osStatus ip_protocol_register(uint8_t protocol, ip_protocol_handler_t handler);
extern osStatus ip_route_set_default_gateway(struct ip_iface *iface, const char *gateway);
extern ssize_t ip_output(uint8_t protocol, const uint8_t *data, size_t len, ip_addr_t src, ip_addr_t dst);
extern struct ip_iface *ip_route_get_iface(ip_addr_t dst);

#endif /* SRC_MIDDLE_MICROPS_IP_H_ */
