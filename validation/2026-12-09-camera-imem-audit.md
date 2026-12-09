# libcamdrv_imem: ALPS versus Nikel stock, 2026-12-09

Conclusion: the MT6797 ION implementation is a plausible next isolated source
candidate. The inspected interfaces, buffer accesses and normal allocation/cache
sequence closely match Nikel stock. It is not yet a verified replacement: no
candidate was compiled or executed. No build, phone access, installation, product
selection, source-driver modification or push occurred during this audit.

## Inputs and ABI

ALPS source: `vendor/mediatek/proprietary/hardware/mtkcam/drv/src/isp/mt6797/imem/`:
`imem_drv.cpp`, `hwutils.cpp`, `imem_drv_imp.h`, Android.mk. Public definitions are
in `drv/include/mt6797/drv/{imem_drv,imem_buffer,hwutils}.h`.
Stock lib/lib64 libcamdrv_imem and the original MIUI dump's libion/libion_mtk
were inspected through ELF symbols, relocations and ARM/Thumb/AArch64 disassembly.
Stock ARM64 packed relocations were decoded before resolving virtual methods.

Stock has 37 ARM32 and 35 ARM64 dynamic exports, and nine direct vendor consumers
per ABI. Seven import IMemDrv::createInstance; camadapter imports
globalcacheFlushAll, while lomohaljni has the dependency without a directly
resolved IMEM import. Factory-returned objects are used through virtual calls.
This vendor-only scan is not a complete dynamic call graph.

Both ABIs' resolved IMemDrvImp table order matches the ALPS declarations:
destructor pair, destroyInstance, init, uninit, reset, allocVirtBuf, freeVirtBuf,
mapPhyAddr, unmapPhyAddr, cacheSyncbyRange, cacheFlushAll, doIonCacheFlush,
allocM4UMemory, freeM4UMemory. IMemDrv/IMemDrvImp tables are 56/68 bytes on ARM32
and 112/136 on ARM64. The virtual destructor entries in the abstract base are
null in stock, while its ten operations are pure virtual. Public virtual order
and method signatures match; unbuilt source is not proof of final generated ABI.

Required dependencies: liblog, libcutils, libstdc++, libm4u, libion, libion_mtk,
libc++, libdl, libc, libm. The normal source selection must define USING_MTK_ION;
otherwise this header selects the legacy PMEM branch, unlike stock.

## Structures

Target ABI layout inferred from declarations, corroborated by stock load/store
offsets (no compiled sizeof probe was run):

| IMEM_BUF_INFO | ARM32 offset | ARM64 offset |
| --- | ---: | ---: |
| size: uint32 | 0 | 0 |
| memID: int32, shared FD | 4 | 4 |
| virtAddr: uintptr_t | 8 | 8 |
| phyAddr: uintptr_t | 12 | 16 |
| bufSecu: int32 | 16 | 24 |
| bufCohe: int32 | 20 | 28 |
| useNoncache: int32 | 24 | 32 |
| Inferred size / alignment | 28 / 4 | 40 / 8 |

Keep virtual addresses pointer-sized. phyAddr carries the 32-bit device MVA,
zero-extended into the pointer-width field on ARM64; this is not a 64-bit physical
address contract. ION handles remain int32 in both ABIs; shared FD and handle are
different resources. Internal stIMEM_MAP_INFO contains two uint32 values; the
map key is uint32 even in stock ARM64. Source insertion is disabled and the ION
path queries mapping each time; do not casually enable caching or widen this map
without analysing all paths. Full private IMemDrvImp/std::map layout is unproven.

## ioctl and kernel boundary

IMEM calls libion/libion_mtk wrappers; it does not issue direct ION ioctl numbers
itself. UAPI and wrapper inspection give:

| Request | ARM32 | ARM64 |
| --- | --- | --- |
| ION_IOC_ALLOC | 0xc0144900 | 0xc0204900 |
| ION_IOC_FREE | 0xc0044901 | 0xc0044901 |
| ION_IOC_SHARE / IMPORT | 0xc0084904 / 0xc0084905 | same |
| ION_IOC_CUSTOM | 0xc0084906 | 0xc0104906 |

The custom outer struct contains uint32 cmd and unsigned-long arg, with sizes
8/16 and pointer offsets 4/8. Original stock wrappers confirm the custom ioctl
encoding; stock allocation uses native size_t len/alignment. Do not replace these
with a single hard-coded ioctl or a fixed-width pointer on both ABIs.

mapPhyAddr imports the FD, submits ION_CMD_MULTIMEDIA=1 / CONFIG_BUFFER=0 with
CAM_IMGI=61, security and coherency, then ION_CMD_SYSTEM=0 / GET_PHYS=1. The inner
union alignment is 4/8; in ion_mm_data the handle offsets are 4/8, module 8/16,
security 12/20 and coherent 16/24. Stock accesses corroborate this layout.
Cache command is SYSTEM=0 / CACHE_SYNC=0: FLUSH_BY_RANGE=2,
INVALID_BY_RANGE=1, INVALID_ALL=7. The current CM13 and ALPS MT6797 M4U port
headers match byte-for-byte. A FLUSH buffer >= 0x3200000 (50 MiB) uses M4U global
flush on CAM_IMGI. The separate globalcacheFlushAll helper uses port 0 in both
source and stock; these two paths must not be conflated.

ALPS kernel reference includes 32-bit compat conversion for ION custom payloads.
The existing userspace ion_drv declarations preserve relevant pointer/enum
layouts, although kernel-only pointer types and includes differ. The reference
kernel handles handle-based range sync without requiring userspace VA/size for
the selected non-VA modes. This does not prove that the installed prebuilt stock
kernel is identical to the local ALPS kernel source; no new ioctl was executed.

## Buffer lifecycle and inherited hazards

Normal ION path matches stock: init reference count + M4U helper + mt_ion_open;
port reconfiguration is explicitly skipped in active source and stock init.
Allocation uses multimedia heap mask 0x400, alignment 0, cached flags 3 if
useNoncache is false, otherwise 0. It retains allocation-handle ownership while
exporting a shared FD and mmap address. Mapping temporarily imports the FD,
configures MVA, retrieves it, then releases the import reference. ION
unmapPhyAddr does not munmap or free the backing allocation. freeVirtBuf performs
import/free, munmap, shared-FD close, then another free for the original allocation
reference. Both frees appear in stock; removing one as an apparent double-free
would change legacy ownership semantics. ALPS reference ion_import takes an
extra reference if the client already owns that buffer.

Several weak failure paths are shared with stock or follow directly from source:

- allocVirtBuf checks mmap against zero, but stock/source ion_mmap returns
  MAP_FAILED (-1) unchanged. The caller can misclassify mapping failure.
- ion_share failure does not unwind the successful allocation handle; map/config
  failures can leave imported references. Error paths require focused review.
- init increments its count and allocates a helper before mt_ion_open failure;
  failure does not roll the state back. uninit tests fd truthiness rather than
  >=0 and does not clamp/reset state, making bad call sequences unsafe.
- cacheFlushAll is a success-returning unsupported operation; doIonCacheFlush
  ignores its requested flush type and uses range flush. Both are legacy stock
  behavior and must not be silently reinterpreted in an ABI-preserving port.

These are offline findings, not observed failures of the current working phone.
They were not patched here. Before a future candidate is promoted, cover
allocation/share/map/import/config failures and repeated init/uninit with mock
or fault-injection tests, while preserving the normal stock ownership contract.

## Preservation and next step

The two stock IMEM libraries were backed up privately. All 20 original vendor
camera baseline files still match their recorded hashes. B6 tuning, metadata,
private B6 provider, 3A, NVRAM, current HAL selection and kernel OTP were untouched.
A future build should use a separately named opt-in module, explicit ION and the
MT6797 headers, then compare generated exports, virtual tables and imports for
both ABIs. Do not replace the working library on this audit alone.

Private evidence: workspace `camera-research/2026-12-09-imem-audit/` contains
stock-elf.json, source-manifest.json, stock-ion-hashes.json, disassembly and
rollback files. The adjacent results JSON records the redacted ABI/layout facts.
