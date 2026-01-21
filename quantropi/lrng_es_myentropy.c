#include "lrng_es_mgr.h"

// late_initcall(myentropy_init);
// Initialization and registration
static int __init myentropy_init(void)
{
    return lrng_es_add(&myentropy_es);
}

// Implement the entropy callback
static u32 myentropy_get(u8 *outbuf, u32 outbuflen)
{
    u32 copied = 0;

    while (copied < outbuflen) {
        u64 noise;

        /* Update this part to use own entropy*/
        noise = ktime_get_ns() ^ rdtsc();
        /****************/

        memcpy(outbuf + copied, &noise,
               min(sizeof(noise), outbuflen - copied));

        copied += sizeof(noise);
    }

    return copied;
}


static struct lrng_es_cb myentropy_es = {
    .name = "myentropy",
    .get_ent = myentropy_get,
    .init = myentropy_init,
    .curr_entropy		= myentropy_entropylevel,
	.max_entropy		= myentropy_poolsize,
	.state			= myentropy_es_state,
	.reset			= NULL,
	.switch_hash		= NULL,
};

