#include "fd_keyguard_client.h"

#include "../../tango/mcache/fd_mcache.h"
#include "../../tango/dcache/fd_dcache.h"
#include "../../util/wksp/fd_wksp.h"

static void *
wksp_alloc_checked( fd_wksp_t * wksp,
                    ulong       align,
                    ulong       footprint ) {
  void * mem = fd_wksp_alloc_laddr( wksp, align, footprint, 1UL );
  FD_TEST( mem );
  return mem;
}

static fd_frag_meta_t *
new_mcache( fd_wksp_t * wksp,
            ulong       depth,
            ulong       seq0 ) {
  void * mem = wksp_alloc_checked( wksp, fd_mcache_align(), fd_mcache_footprint( depth, 0UL ) );
  return fd_mcache_join( fd_mcache_new( mem, depth, 0UL, seq0 ) );
}

static uchar *
new_dcache( fd_wksp_t * wksp,
            ulong       data_sz ) {
  void * mem = wksp_alloc_checked( wksp, fd_dcache_align(), fd_dcache_footprint( data_sz, 0UL ) );
  return fd_dcache_join( fd_dcache_new( mem, data_sz, 0UL ) );
}

static void
fill_sig( uchar * dst,
          uchar   val ) {
  memset( dst, val, 64UL );
}

static void
test_vote_client_accepts_truncated_response_meta( fd_wksp_t * wksp ) {
  ulong const depth = 4UL;
  ulong const mtu   = 128UL;

  fd_frag_meta_t * request_mcache  = new_mcache( wksp, depth, 0UL );
  fd_frag_meta_t * response_mcache = new_mcache( wksp, depth, 0UL );
  FD_TEST( request_mcache  );
  FD_TEST( response_mcache );

  uchar * request_dcache  = new_dcache( wksp, fd_dcache_req_data_sz( mtu, depth, 1UL, 1 ) );
  uchar * response_dcache = new_dcache( wksp, fd_dcache_req_data_sz( mtu, depth, 1UL, 1 ) );
  FD_TEST( request_dcache  );
  FD_TEST( response_dcache );

  uchar client_mem[ FD_KEYGUARD_CLIENT_FOOTPRINT ] __attribute__((aligned(FD_KEYGUARD_CLIENT_ALIGN)));
  fd_keyguard_client_t * client = fd_keyguard_client_join( fd_keyguard_client_new(
      client_mem, request_mcache, request_dcache, response_mcache, response_dcache, mtu ) );
  FD_TEST( client );

  ulong   response_chunk = fd_dcache_compact_chunk0( fd_wksp_containing( response_dcache ), response_dcache );
  uchar * response       = fd_chunk_to_laddr( fd_wksp_containing( response_dcache ), response_chunk );
  fill_sig( response,      0x11 );
  fill_sig( response+64UL, 0x22 );

  /* Publish a response whose metadata advertises only one signature.  The
     vote client still copies two signatures when authority_idx is present. */
  fd_mcache_publish( response_mcache, depth, 0UL, 0UL, response_chunk, 64UL, 0UL, 0UL, 0UL );

  uchar signatures[ 128 ];
  memset( signatures, 0, sizeof(signatures) );

  uchar msg[1] = { 0 };
  fd_keyguard_client_vote_txn_sign( client, signatures, 0UL, msg, sizeof(msg) );

  for( ulong i=0UL; i<64UL; i++ ) FD_TEST( signatures[ i      ]==(uchar)0x11 );
  for( ulong i=0UL; i<64UL; i++ ) FD_TEST( signatures[ i+64UL ]==(uchar)0x22 );
}

int
main( int     argc,
      char ** argv ) {
  fd_boot( &argc, &argv );

  fd_wksp_t * wksp = fd_wksp_new_anonymous( FD_SHMEM_NORMAL_PAGE_SZ, 16UL, fd_log_cpu_id(), "keyguard_poc", 0UL );
  FD_TEST( wksp );

  test_vote_client_accepts_truncated_response_meta( wksp );

  fd_wksp_delete_anonymous( wksp );

  FD_LOG_NOTICE(( "pass" ));
  fd_halt();
  return 0;
}
