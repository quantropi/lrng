#include "lrng_drng_mgr.h"

struct my_drng_ctx {
    u8 state[32];
};

static int my_drng_alloc(void **drng, u32 sec_strength)
{
    struct my_drng_ctx *ctx;

    ctx = kzalloc(sizeof(*ctx), GFP_KERNEL);
    if (!ctx)
        return -ENOMEM;

    *drng = ctx;
    return 0;
}

static void my_drng_dealloc(void *drng)
{
    kzfree(drng);
}

static int my_drng_seed(void *drng, const u8 *inbuf, u32 inbuflen)
{
    struct my_drng_ctx *ctx = drng;

    crypto_shash_digest(inbuf, inbuflen, ctx->state);
    return 0;
}

static int my_drng_generate(void *drng, u8 *outbuf, u32 outbuflen)
{
    struct my_drng_ctx *ctx = drng;

    memcpy(outbuf, ctx->state, min(outbuflen, 32));
    return 0;
}

static struct lrng_drng_cb my_drng_cb = {
    .name           = "mydrng",
    .drng_alloc     = my_drng_alloc,
    .drng_dealloc   = my_drng_dealloc,
    .drng_seed      = my_drng_seed,
    .drng_generate  = my_drng_generate,
    .sec_strength   = 256,
};

// subsys_initcall(my_drng_init);
// Register your DRNG during early init
static int __init my_drng_init(void)
{
    return lrng_set_drng_cb(&my_drng_cb);
}