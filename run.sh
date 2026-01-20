#!/bin/bash
set -e

case $1 in
    test)
        for p in ../kernel_patches/v6.8/v54-00*.patch; do
            echo "Applying $p" 
            [[ "$p" == *cover-letter* ]] && continue
            patch -p1 --dry-run < "$p" || echo "$p FAILED"
        done
        for p in ../kernel_patches/v6.8/v54-0{1,2}-*.patch; do
            echo "Applying $p" 
            patch -p1 --dry-run < "$p" || echo "$p FAILED"
        done
        ;;
    patch)
        for p in ../kernel_patches/v6.8/v54-00*.patch; do
            echo "Applying $p" 
            [[ "$p" == *cover-letter* ]] && continue
            patch -p1 < "$p" || { echo "$p FAILED, fix manually"; break; }
        done
        for p in ../kernel_patches/v6.8/v54-0{1,2}-*.patch; do
            echo "Applying $p" 
            patch -p1 < "$p" || { echo "$p FAILED, fix manually"; break; }
        done
        ;;
    verify)
        echo "=== LRNG Status Check ==="
        echo "Entropy available: $(cat /proc/sys/kernel/random/entropy_avail)"
        echo "Pool size: $(cat /proc/sys/kernel/random/poolsize)"
        echo ""
        echo "Kernel parameters:"
        grep -o "lrng_[a-z_]*" /proc/cmdline 2>/dev/null || echo "None"
        echo ""
        echo "Active modules:"
        lsmod | grep -i lrng || echo "None (built-in)"
        echo ""
        echo "dmesg LRNG entries:"
        dmesg | grep -i lrng | tail -5
        ;;
esac