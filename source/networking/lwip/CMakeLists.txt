set(TARGET lwipstack_freertos_${TI_SDK_CONFIG})

# Core components (including IPv4 base stacks)
set(LWIP_CORE_SRCS
    lwip_stack/src/core/init.c
    lwip_stack/src/core/def.c
    lwip_stack/src/core/dns.c
    lwip_stack/src/core/inet_chksum.c
    lwip_stack/src/core/ip.c
    lwip_stack/src/core/mem.c
    lwip_stack/src/core/memp.c
    lwip_stack/src/core/netif.c
    lwip_stack/src/core/pbuf.c
    lwip_stack/src/core/raw.c
    lwip_stack/src/core/stats.c
    lwip_stack/src/core/sys.c
    lwip_stack/src/core/tcp.c
    lwip_stack/src/core/tcp_in.c
    lwip_stack/src/core/tcp_out.c
    lwip_stack/src/core/udp.c
    lwip_stack/src/core/timeouts.c
    lwip_stack/src/core/ipv4/acd.c
    lwip_stack/src/core/ipv4/autoip.c
    lwip_stack/src/core/ipv4/dhcp.c
    lwip_stack/src/core/ipv4/etharp.c
    lwip_stack/src/core/ipv4/icmp.c
    lwip_stack/src/core/ipv4/igmp.c
    lwip_stack/src/core/ipv4/ip4.c
    lwip_stack/src/core/ipv4/ip4_addr.c
    lwip_stack/src/core/ipv4/ip4_frag.c)

# Mandatory baseline Ethernet interface driver
set(LWIP_NETIF_SRCS lwip_stack/src/netif/ethernet.c)

# OS API files (sequential sockets / threads) - used ONLY for FreeRTOS
set(LWIP_API_SRCS
    lwip_stack/src/api/api_lib.c
    lwip_stack/src/api/netdb.c
    lwip_stack/src/api/err.c
    lwip_stack/src/api/if_api.c
    lwip_stack/src/api/sockets.c
    lwip_stack/src/api/netbuf.c
    lwip_stack/src/api/netifapi.c
    lwip_stack/src/api/tcpip.c
    lwip_stack/src/api/api_msg.c)

add_library(${TARGET} STATIC
            ${LWIP_CORE_SRCS}
            ${LWIP_NETIF_SRCS}
            ${LWIP_API_SRCS}
            lwip_port/freertos/src/sys_arch.c)

target_include_directories(${TARGET} PUBLIC lwip_port/freertos/include lwip_port/include lwip_stack/src/include)

target_link_libraries(${TARGET} PUBLIC arch_${TI_SDK_CONFIG} freertos_${TI_SDK_CONFIG})

ti_sdk_library_post_build_steps(${TARGET})
