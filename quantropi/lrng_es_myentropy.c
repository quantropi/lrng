#include "lrng_es_mgr.h"


static void myentropy_get(struct entropy_buf *eb,
                         u32 requested_bits,
                         bool fully_seeded)
{
    u32 bits = 64; /* conservative estimate */

    /* collect raw entropy */
    get_my_entropy(eb->e[lrng_ext_es_myentropy],
			&eb->e_bits[lrng_ext_es_myentropy], requested_bits);

    eb->e_bits[lrng_ext_es_myentropy] = bits;
}

struct lrng_es_cb lrng_es_myentropy = {
    .name               = "myentropy",
    .init               = my_entropy_init,
    .get_ent            = myentropy_get,
    .curr_entropy		= myentropy_entropylevel,
	.max_entropy		= myentropy_poolsize,
	.state			    = myentropy_es_state,
	.reset			    = NULL,
};

/******************EDIT lrng_es_mgr.h ***************Order must match lrng_es[] exactly*/
enum lrng_external_es {
	lrng_ext_link = lrng_int_es_last - 1,	/* Link entry */
#ifdef CONFIG_LRNG_JENT
	lrng_ext_es_jitter,			/* Jitter RNG */
#endif
....
#ifdef CONFIG_LRNG_MYENTROPY
	lrng_ext_es_myentropy,			
#endif
	lrng_ext_es_aux,			/* MUST BE LAST ES! */
	lrng_ext_es_last			/* MUST be the last entry */
};
/******************EDIT lrng_es_mgr.c ***************Order must match lrng_external_es exactly*/
struct lrng_es_cb *lrng_es[] = {
#ifdef CONFIG_LRNG_IRQ
    &lrng_es_irq,
#endif
    ...
#ifdef CONFIG_LRNG_MYENTROPY
    &lrng_es_myentropy,
#endif
    &lrng_es_aux
};


// Initialization and registration
static int __init lrng_es_myentropy_init(void)
{
    my_entropy_init();
    return 0;
}
early_initcall(lrng_es_myentropy_init);