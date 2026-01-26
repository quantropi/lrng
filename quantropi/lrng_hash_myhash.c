#include <crypto/hash.h>
#include "lrng_hash.h"

struct myhash_ctx {
    struct crypto_shash *tfm;
    struct shash_desc desc;
};

static int myhash_init(struct lrng_hash *hash)
{
    struct myhash_ctx *ctx;

    ctx = kzalloc(sizeof(*ctx), GFP_KERNEL);
    if (!ctx)
        return -ENOMEM;

    ctx->tfm = crypto_alloc_shash("sha512", 0, 0);
    if (IS_ERR(ctx->tfm))
        return PTR_ERR(ctx->tfm);

    ctx->desc.tfm = ctx->tfm;
    hash->hash_ctx = ctx;

    crypto_shash_init(&ctx->desc);
    return 0;
}

static void myhash_update(struct lrng_hash *hash,
                          const u8 *inbuf, u32 inbuflen)
{
    struct myhash_ctx *ctx = hash->hash_ctx;
    crypto_shash_update(&ctx->desc, inbuf, inbuflen);
}

static void myhash_final(struct lrng_hash *hash, u8 *outbuf)
{
    struct myhash_ctx *ctx = hash->hash_ctx;
    crypto_shash_final(&ctx->desc, outbuf);
}


static struct lrng_hash_cb myhash_cb = {
    .name       = "myhash",
    .digestsize = 64,
    .statesize  = sizeof(struct myhash_ctx),
    .init       = myhash_init,
    .update     = myhash_update,
    .final      = myhash_final,
    .zero        = myhash_zero,
};


// register hash with LRNG
static int __init myhash_register(void)
{
    return lrng_set_hash_cb(&myhash_cb);
}
late_initcall(myhash_register);