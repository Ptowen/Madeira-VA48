/* VA48: opt-in early reservation for a single UE pool. Never replace a mapping.
 * Keep the bottom 8 GiB of the high band for FEX and the top 4 GiB for Wine.
 * Also consider the low band if the host allocator has left it available. */
static void ios_va48_early(void)
{
    const uint64_t gb = 1ULL << 30, need = 48 * gb;
    task_vm_info_data_t vmi = {0};
    mach_msg_type_number_t count = TASK_VM_INFO_COUNT;
    uint64_t ceiling, lo, hi, base;
    unsigned band, tries = 0;
    if (ios_jumbo_hold_size || madeira_cfg_int("jumbo-mb",0) != 49152 ||
        madeira_cfg_int("jumbo-keep-mb",0) != 49152) return;
    if (task_info(mach_task_self(), TASK_VM_INFO, (task_info_t)&vmi, &count) != KERN_SUCCESS ||
        !vmi.max_address) {
        dprintf(2,"[va48] no task ceiling; using stock path\n");
        return;
    }
    ceiling = vmi.max_address;
    if (ceiling > 512 * gb) ceiling = 512 * gb;
    for (band = 0; band < 2; ++band) {
        lo = (band ? 4 : 456) * gb;
        hi = band && ceiling > 64 * gb ? 64 * gb : ceiling;
        if (!band && hi >= 4 * gb) hi -= 4 * gb;
        if (hi < lo + need) continue;
        for (base = (hi - need) & ~65535ULL; base >= lo; base -= 64ULL << 20) {
            mach_vm_address_t a = base;
            ++tries;
            if (mach_vm_map(mach_task_self(), &a, need, 0, VM_FLAGS_FIXED,
                            MEMORY_OBJECT_NULL, 0, 0, PROT_NONE, VM_PROT_ALL,
                            VM_INHERIT_COPY) != KERN_SUCCESS) continue;
            ios_jumbo_hold_base = (uintptr_t)a;
            ios_jumbo_hold_size = ios_jumbo_hold_min = ios_jumbo_hold_keep = need;
            dprintf(2,"[va48] held 49152 MiB at 0x%llx after %u attempts\n",
                    (unsigned long long)a,tries);
            return;
        }
    }
    dprintf(2,"[va48] no full window ceiling=0x%llx tries=%u; using stock path\n",
            (unsigned long long)ceiling,tries);
}
