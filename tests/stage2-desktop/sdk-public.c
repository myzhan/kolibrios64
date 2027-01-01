#include "trace.h"
/* Round-trip the SDK's bundled public server certificate through the
   original registry, public point and TLS wire-format interfaces. */
#include <string.h>
#include <mbedtls/certs.h>
#include <mbedtls/ecp.h>
#include <mbedtls/x509_crt.h>

#define EXPECT(test) do { if (!(test)) { printf("Public format line %d\n",__LINE__); return 1; } } while (0)
#define OK(expr) do { int rc=(expr); if (rc) { printf("Public format line %d returned %d\n",__LINE__,rc); return 1; } } while (0)

static int formats(mbedtls_x509_crt *cert,mbedtls_ecp_keypair *copy,
                   mbedtls_ecp_group *group,mbedtls_ecp_point *point)
{
    OK(mbedtls_x509_crt_parse_der(cert,mbedtls_test_srv_crt_ec_der,mbedtls_test_srv_crt_ec_der_len));
    EXPECT(mbedtls_pk_can_do(&cert->pk,MBEDTLS_PK_ECDSA));
    const mbedtls_ecp_keypair *server=mbedtls_pk_ec(cert->pk);
    const mbedtls_ecp_curve_info *info=CALL(mbedtls_ecp_curve_info_from_grp_id)(server->grp.id);
    EXPECT(info && info->grp_id==server->grp.id);
    EXPECT(CALL(mbedtls_ecp_curve_info_from_name)(info->name)==info);
    EXPECT(CALL(mbedtls_ecp_curve_info_from_tls_id)(info->tls_id)==info);
    const mbedtls_ecp_curve_info *registry=CALL(mbedtls_ecp_curve_list)();
    const mbedtls_ecp_group_id *ids=CALL(mbedtls_ecp_grp_id_list)();
    while (registry->grp_id!=MBEDTLS_ECP_DP_NONE && registry->grp_id!=info->grp_id) ++registry;
    while (*ids!=MBEDTLS_ECP_DP_NONE && *ids!=info->grp_id) ++ids;
    EXPECT(registry==info && *ids==info->grp_id);

    OK(CALL(mbedtls_ecp_group_copy)(&copy->grp,&server->grp));
    OK(CALL(mbedtls_ecp_copy)(&copy->Q,&server->Q));
    EXPECT(!CALL(mbedtls_ecp_is_zero)(&copy->Q));
    OK(CALL(mbedtls_ecp_check_pubkey)(&copy->grp,&copy->Q));
    OK(CALL(mbedtls_ecp_group_load)(group,info->grp_id));
    char x[160],y[160];
    size_t len;
    OK(mbedtls_mpi_write_string(&copy->Q.X,16,x,sizeof(x),&len));
    OK(mbedtls_mpi_write_string(&copy->Q.Y,16,y,sizeof(y),&len));
    OK(CALL(mbedtls_ecp_point_read_string)(point,16,x,y));
    OK(CALL(mbedtls_ecp_point_cmp)(point,&server->Q));

    unsigned char raw[MBEDTLS_ECP_MAX_PT_LEN],wire[4+sizeof(raw)];
    size_t n,header;
    OK(CALL(mbedtls_ecp_point_write_binary)(group,point,MBEDTLS_ECP_PF_UNCOMPRESSED,&n,raw,sizeof(raw)));
    EXPECT(n==1+2*((info->bit_size+7)/8) && raw[0]==4);
    OK(CALL(mbedtls_ecp_point_read_binary)(group,point,raw,n));
    OK(CALL(mbedtls_ecp_point_cmp)(point,&server->Q));
    OK(CALL(mbedtls_ecp_tls_write_group)(group,&header,wire,sizeof(wire)));
    EXPECT(header==3 && wire[0]==3 && (wire[1]*256+wire[2])==info->tls_id);
    OK(CALL(mbedtls_ecp_tls_write_point)(group,point,MBEDTLS_ECP_PF_UNCOMPRESSED,
                                         &len,wire+header,sizeof(wire)-header));
    EXPECT(len==n+1 && wire[header]==n && !memcmp(wire+header+1,raw,n));

    const unsigned char *cursor=wire;
    mbedtls_ecp_group_id id=MBEDTLS_ECP_DP_NONE;
    OK(CALL(mbedtls_ecp_tls_read_group_id)(&id,&cursor,header+len));
    EXPECT(cursor==wire+header && id==info->grp_id);
    cursor=wire;
    OK(CALL(mbedtls_ecp_tls_read_group)(group,&cursor,header+len));
    EXPECT(cursor==wire+header && group->id==id);
    OK(CALL(mbedtls_ecp_tls_read_point)(group,point,&cursor,len));
    EXPECT(cursor==wire+header+len);
    OK(CALL(mbedtls_ecp_point_cmp)(point,&server->Q));
    return 0;
}

int main(void)
{
    mbedtls_x509_crt cert;
    mbedtls_ecp_keypair copy;
    mbedtls_ecp_group group;
    mbedtls_ecp_point point;
    mbedtls_x509_crt_init(&cert);
    CALL(mbedtls_ecp_keypair_init)(&copy);
    CALL(mbedtls_ecp_group_init)(&group);
    CALL(mbedtls_ecp_point_init)(&point);
    int result=formats(&cert,&copy,&group,&point);
    CALL(mbedtls_ecp_point_free)(&point);
    CALL(mbedtls_ecp_group_free)(&group);
    CALL(mbedtls_ecp_keypair_free)(&copy);
    mbedtls_x509_crt_free(&cert);
    return result;
}
