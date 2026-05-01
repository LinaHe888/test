#include "../fd_util.h"
#include "fd_tar.h"

static void
test_genesis_tar_size_overflow( void ) {
  fd_tar_meta_t meta[1];
  memset( meta, 0, sizeof(meta) );
  memcpy( meta->name, "genesis.bin", 11UL );

  /* OLDGNU binary size.  fd_tar_meta_get_size currently accepts this as
     ULONG_MAX instead of rejecting it as an invalid genesis blob size. */
  meta->size[0] = (char)0x80;
  memset( meta->size+4, 0xff, 8UL );

  ulong blob_sz = fd_tar_meta_get_size( meta );
  FD_TEST( blob_sz==ULONG_MAX );

  /* This is the vulnerable check from fd_genesi_tile.c:

       FD_TEST( actual_decompressed_sz>=512UL+blob_sz );

     With blob_sz==ULONG_MAX, the addition wraps to 511 and the check
     passes for a 512-byte archive containing only the header. */
  ulong actual_decompressed_sz = 512UL;
  FD_TEST( actual_decompressed_sz >= 512UL + blob_sz );

  ulong needed;
  FD_TEST( __builtin_uaddl_overflow( 512UL, blob_sz, &needed ) );
}

static void
test_invalid_octal_size_is_accepted( void ) {
  fd_tar_meta_t meta[1];
  memset( meta, 0, sizeof(meta) );

  memcpy( meta->size, "99999999999", 11UL );
  meta->size[11] = '\0';

  /* The function contract says ULONG_MAX means parsing failed.  The
     current parser accepts non-octal digits and returns a regular size. */
  FD_TEST( fd_tar_meta_get_size( meta )!=ULONG_MAX );
}

int
main( int     argc,
      char ** argv ) {
  fd_boot( &argc, &argv );

  test_genesis_tar_size_overflow();
  test_invalid_octal_size_is_accepted();

  FD_LOG_NOTICE(( "pass" ));
  fd_halt();
  return 0;
}
