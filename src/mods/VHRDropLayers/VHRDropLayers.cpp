/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.1
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/VHRDropLayers/VHRDropLayers.cpp
 * Content size  : 12385
 * Date / Time   : 01-01-2027 21:34:10
 * MD5           : 5740ae45016bb07c52aefd458de4c688
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2027 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#include "VHRDropLayers.hpp"
#include "RDBG/RDBG.hpp"
#include "vhfsys.hpp"

#include <array>

// Logger ID
#define DBGMOD_RDRP 1

namespace
{

    template <size_t N>
    void AppendNonZero(std::vector<uint8_t> &out, const std::array<uint8_t, N> &arr)
    {
        for (uint8_t v : arr)
            if (v)
                out.push_back(v);
    }

} // namespace

// -----------------------------------------------------------------------------------
VHRDropLayers::VHRDropLayers() {}

// -----------------------------------------------------------------------------------
verr VHRDropLayers::Process(
    const std::vector<uint8_t> &srcblock,
    size_t offs,
    uint16_t qwdt,
    uint16_t bcnt,
    uint8_t laysmax,
    int fmtver,
    std::string fnamelog)
{
    // Setup logger
    dbg.setid(DBGMOD_RDRP, fnamelog);

    blocksize_ = qwdt;

    artefact_bin = ProcessBlocks(srcblock, offs, qwdt, bcnt, laysmax);
    if (artefact_bin.empty())
        return verrmsg(1, "ProcessBlocks() failed");

    artefact_rtbl = AssembleTable(fmtver);
    if (artefact_rtbl.empty())
        return verrmsg(2, "AssemblyTable() failed");

    DumpTable();

    dbg.i1t("Final RDropblock size %d bytes\n\n",
            static_cast<int>(artefact_rtbl.size()));

    return vok;
}

// -----------------------------------------------------------------------------------
std::vector<uint8_t> VHRDropLayers::getResultBin()
{
    return artefact_bin;
}

// -----------------------------------------------------------------------------------
std::vector<uint8_t> VHRDropLayers::getResultTbl()
{
    return artefact_rtbl;
}

// -----------------------------------------------------------------------------------
int VHRDropLayers::nonEmptyLayersCount()
{
    for (int i = LAY_COUNT_MAX; i; i--)
    {
        if (!premeta[i - 1].empty())
            return i;
    }
    return 0;
}

// -----------------------------------------------------------------------------------
void VHRDropLayers::GenerateMetaAndPremeta()
{
    for (int i = 0; i < LAY_COUNT_MAX; i++)
    {
        meta[i].GenerateMetaLayer(droptbl[i].data());
        premeta[i].set(meta[i].getarr());
    }
}

// -----------------------------------------------------------------------------------
std::vector<uint8_t> VHRDropLayers::AssembleLayer(int ll)
{
    std::vector<uint8_t> rarr;
    rarr.reserve(4 + 32 + 256);

    // write meta-hdr bytes
    const std::array<uint8_t, 4> &metahdr = premeta[ll].getarr();
    rarr.insert(rarr.end(), metahdr.begin(), metahdr.end());

    // write nonzero meta and layer values
    AppendNonZero(rarr, meta[ll].getarr());
    AppendNonZero(rarr, droptbl[ll].data());

    return rarr;
}

// -----------------------------------------------------------------------------------
std::vector<uint8_t> VHRDropLayers::AssembleTable(int fmtver)
{
    if (fmtver == 2)
        return AssembleTableV2();

    // v1 (default): 1-byte laycount, zero-stripping, no padding
    std::vector<uint8_t> rarr;

    const int laycnt = nonEmptyLayersCount();
    rarr.push_back(static_cast<uint8_t>(laycnt));

    // rdrop layerhdr + layermeta + layers ( skipping zeros )
    for (int ll = 0; ll < laycnt; ll++)
    {
        std::vector<uint8_t> r = AssembleLayer(ll);
        rarr.insert(rarr.end(), r.begin(), r.end());
    }
    return rarr;
}

// -----------------------------------------------------------------------------------
std::vector<uint8_t> VHRDropLayers::AssembleTableV2()
{
    std::vector<uint8_t> rarr;

    const int laycnt = nonEmptyLayersCount();

    // laycount_exp: smallest power of 2 >= laycnt (max 32 -> exp 5)
    int laycount_exp = 0;
    while ((1 << laycount_exp) < laycnt && laycount_exp < 5)
        laycount_exp++;
    const int laycount = 1 << laycount_exp;

    // bsize_exp: log2(blocksize_), blocksize must be power of 2 (validated at CLI)
    int bsize_exp = 0;
    uint16_t bs = blocksize_;
    while (bs > 1)
    {
        bs >>= 1;
        bsize_exp++;
    }

    // v2 header: 2 bytes (laycount_exp, bsize_exp)
    rarr.push_back(static_cast<uint8_t>(laycount_exp));
    rarr.push_back(static_cast<uint8_t>(bsize_exp));

    // Write all layers from 0 to laycount-1 (including empty ones)
    for (int ll = 0; ll < laycount; ll++)
    {
        // premeta: full 4-byte mask (always written, even if zero)
        const std::array<uint8_t, 4> &premeta_mask = premeta[ll].getarr();
        rarr.insert(rarr.end(), premeta_mask.begin(), premeta_mask.end());

        // meta_nonzero: only non-zero bytes from meta[ll]
        const std::array<uint8_t, 32> &meta_arr = meta[ll].getarr();
        std::vector<uint8_t> meta_nz;
        meta_nz.reserve(32);
        for (int i = 0; i < 32; i++)
            if (meta_arr[i])
                meta_nz.push_back(meta_arr[i]);
        rarr.insert(rarr.end(), meta_nz.begin(), meta_nz.end());

        // padding after meta to even length
        if (meta_nz.size() % 2 != 0)
            rarr.push_back(0);

        // vals_nonzero: only non-zero bytes from droptbl[ll]
        const std::array<uint8_t, 256> &dtbl = droptbl[ll].data();
        std::vector<uint8_t> vals_nz;
        vals_nz.reserve(256);
        for (int i = 0; i < 256; i++)
            if (dtbl[i])
                vals_nz.push_back(dtbl[i]);
        rarr.insert(rarr.end(), vals_nz.begin(), vals_nz.end());

        // padding after vals to even length
        if (vals_nz.size() % 2 != 0)
            rarr.push_back(0);
    }

    return rarr;
}

// -----------------------------------------------------------------------------------
bool VHRDropLayers::SaveRDropLayersAsSingleFiles(std::string basefname)
{
    const int laycnt = nonEmptyLayersCount();
    for (int i = 0; i < laycnt; i++)
    {
        std::vector<uint8_t> vec(droptbl[i].data().begin(),
                                 droptbl[i].data().end());
        std::string fname = basefname + "_tbl_" + std::to_string(i) + ".bin";
        if (!writeVectorToFile(fname, vec))
            return false;
    }
    return true;
}

// -----------------------------------------------------------------------------------
bool VHRDropLayers::writeVectorToFile(const std::string &filename,
                                      const std::vector<uint8_t> &data)
{
    return VHFSYS::WriteVectorToFile(filename, data) == VHFSYS::vok;
}

// -----------------------------------------------------------------------------------
uint8_t VHRDropLayers::misc_symreso(uint8_t sym)
{
    return (!sym) ? 1 : (32 - __builtin_clz(sym));
}

// -----------------------------------------------------------------------------------
uint8_t VHRDropLayers::misc_blkreso(const uint8_t *ptr, uint16_t len)
{
    uint8_t rmax = 0;
    for (int i = 0; i < len; i++)
    {
        uint8_t r = misc_symreso(ptr[i]);
        if (r > rmax)
            rmax = r;
    }
    return rmax ? rmax : 1;
}

// -----------------------------------------------------------------------------------
void VHRDropLayers::clear()
{
    for (int i = 0; i < LAY_COUNT_MAX; i++)
        droptbl[i].clear();
}

// -----------------------------------------------------------------------------------
int VHRDropLayers::ResolveLayerCount(uint8_t laysmax) const
{
    int laycnt = static_cast<int>(laysmax);
    if (laycnt < 1 || laycnt > LAY_COUNT_MAX)
        laycnt = LAY_COUNT_MAX;
    return laycnt;
}

// -----------------------------------------------------------------------------------
std::vector<uint8_t> VHRDropLayers::ExtractCell(
    const std::vector<uint8_t> &arrbin,
    size_t offs,
    uint16_t celln,
    uint16_t cellwdt) const
{
    const size_t start = offs + celln * cellwdt;

    if (start >= arrbin.size())
        return {};

    size_t bleft = arrbin.size() - start;
    size_t clen = (bleft < cellwdt) ? bleft : cellwdt;
    if (bleft < cellwdt)
    {
        asm("nop");
    }

    return std::vector<uint8_t>(arrbin.begin() + start,
                                arrbin.begin() + start + clen);
}

// -----------------------------------------------------------------------------------
void VHRDropLayers::LogCellSqueeze(int celln, VHRDropSqueezeRange &blk)
{
    dbg.i1t("Cell #%.3d   ", celln);
    dbg.i1t("satcnt=%.3d  ", blk.count());
    dbg.mem(blk.ptrsorted(), blk.count());
    dbg.nwl();
}

// -----------------------------------------------------------------------------------
void VHRDropLayers::ProcessCellLayers(
    std::vector<uint8_t> &arrcell,
    uint16_t celln,
    int laycnt)
{
    for (int i = 0; i < laycnt; i++)
    {
        VHRDropSqueezeRange blk(arrcell);
        LogCellSqueeze(celln, blk);

        int dropidx = 0;
        const int depth = (blk.count() > laycnt) ? laycnt : blk.count();
        if (blk.islinear(static_cast<uint8_t>(depth), &dropidx))
            break;

        blk.ApplyColorDrop(
            arrcell.data(),
            static_cast<int>(arrcell.size()),
            static_cast<uint8_t>(dropidx));
        droptbl[dropidx].set(celln, blk.delta());
    }
}

// -----------------------------------------------------------------------------------
std::vector<uint8_t> VHRDropLayers::ProcessBlocks(
    const std::vector<uint8_t> &arrbin,
    size_t offset,
    uint16_t cellwdt,
    uint16_t bcount,
    uint8_t laysmax)
{
    dbg.msg("ResoDrop : ProcessBlocks() ");
    clear();

    std::vector<uint8_t> r;
    r.reserve(arrbin.size());
    const int laycnt = ResolveLayerCount(laysmax);

    // Check bounds
    size_t volume = cellwdt * bcount;
    // const int64_t bounds = static_cast<int64_t>(param_offs) + volume;
    // if (bounds < 0 || static_cast<size_t>(bounds) > arrsrc.size())
    //     return eError_BoundsCheckFailed;

    // Head
    if (offset)
    {
        r.insert(r.end(), arrbin.begin(), arrbin.begin() + offset);
    }

    // Blocks
    for (int celln = 0; celln < bcount; celln++)
    {
        std::vector<uint8_t> arrcell = ExtractCell(arrbin, offset, celln, cellwdt);
        if (arrcell.empty())
            return {};

        ProcessCellLayers(arrcell, celln, laycnt);
        r.insert(r.end(), arrcell.begin(), arrcell.end());
    }

    // Tail avail ?
    size_t tailpos = offset + volume;
    if(tailpos < arrbin.size()) {
        r.insert(r.end(), arrbin.begin() + tailpos, arrbin.end());
    }

    dbg.nwl();
    GenerateMetaAndPremeta();
    dbg.nwl();
    return r;
}

// -----------------------------------------------------------------------------------
void VHRDropLayers::DumpTableHeader(int laycnt)
{
    dbg.msg("Color & Resolution drop tables:");
    dbg.i1t("Layers count %d", laycnt);
    dbg.nwl();
}

// -----------------------------------------------------------------------------------
void VHRDropLayers::DumpLayerStats(int layn, uint8_t reso)
{
    const int bytes_pre = 4;
    const int bytes_meta = meta[layn].nonzerocnt();
    const int bytes_dtbl = droptbl[layn].nonzerocnt();

    dbg.i2t("LAY #%2d  R[%d]  ", layn, reso);
    dbg.i3t(" %d + %2d + %3d  ", bytes_pre, bytes_meta, bytes_dtbl);
    dbg.i1t(" = %3d Bytes    ", bytes_pre + bytes_meta + bytes_dtbl);
}

// -----------------------------------------------------------------------------------
void VHRDropLayers::DumpLayerMeta(int layn)
{
    VHRDropLayer &t = droptbl[layn];
    const uint8_t reso = misc_blkreso(t.ptr(), static_cast<uint16_t>(t.size()));
    DumpLayerStats(layn, reso);

    std::vector<uint8_t> vec1(premeta[layn].getarr().begin(),
                              premeta[layn].getarr().end());
    std::vector<uint8_t> vec2(meta[layn].getarr().begin(),
                              meta[layn].getarr().end());
    dbg.mem(vec1);
    dbg.ttt("   ");
    dbg.mem(vec2);
    dbg.nwl();
}

// -----------------------------------------------------------------------------------
void VHRDropLayers::DumpLayerTable(int layn)
{
    VHRDropLayer &t = droptbl[layn];
    const uint8_t reso = misc_blkreso(t.ptr(), static_cast<uint16_t>(t.size()));
    dbg.i1t("Table #%d ", layn);
    dbg.i2t(" R[%d] Marked=%d\n", reso, meta[layn].CalcCount());
    dbg.blk(t.ptr(), 256);
    dbg.nwl();
}

// -----------------------------------------------------------------------------------
void VHRDropLayers::DumpTable()
{
    const int laycnt = nonEmptyLayersCount();
    DumpTableHeader(laycnt);

    for (int i = 0; i < laycnt; i++)
        DumpLayerMeta(i);
    dbg.nwl();

    for (int i = 0; i < laycnt; i++)
        DumpLayerTable(i);

    dbg.fls();
}
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/mods/VHRDropLayers/VHRDropLayers.cpp
 * Revision         : 0.2.1
 * Content size     : 12385
 * Date / Time      : 01-01-2027 21:34:10
 * MD5              : 5740ae45016bb07c52aefd458de4c688
 * Copyright        : © 2027 Viktor Glebov
 * ====================================================================== */