include '../common/cmm64.inc'
include '../common/network.inc'
include 'core.inc'
DNS_HEADER = 12
REPLY_LIMIT = 1
virtual at dns_space
hostname rb 256
query rb 272
query_length rd 1
answer rb NET_UDP_PAYLOAD
addresses rd 1
reply_count rd 1
config rb NET_CONFIG_SIZE
assert $ - dns_space <= 4096
end virtual
clock_ticks = cmm_ticks
include '../common/dns-resolve.inc'
