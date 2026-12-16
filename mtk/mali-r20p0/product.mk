# libgralloc_extra is a link-time module in mtk/camera/pie/Android.mk.
nikel_gpu_root := device/xiaomi/nikel/mtk/mali-r20p0/stage
nikel_gpu_files := $(foreach abi,lib lib64,$(addprefix $(abi)/,\
    egl/libGLES_mali.so hw/gralloc.mt6797.so hw/hwcomposer.mt6797.so \
    libged.so libgpu_aux.so libgem.so libge_nikel.so libdisp_nkl.so \
    libui_ext.so vendor.mediatek.hardware.pq@2.0_vendor.so \
    vendor.mediatek.hardware.power@1.1_vendor.so))
$(foreach file,$(nikel_gpu_files) lib/libgralloc_extra.so lib64/libgralloc_extra.so,\
    $(if $(wildcard $(nikel_gpu_root)/$(file)),,$(error Missing SHIFT file $(file))))
PRODUCT_COPY_FILES := $(filter-out $(addprefix %:system/,$(nikel_gpu_files)),$(PRODUCT_COPY_FILES))
PRODUCT_COPY_FILES += $(foreach file,$(nikel_gpu_files),$(nikel_gpu_root)/$(file):system/$(file))
