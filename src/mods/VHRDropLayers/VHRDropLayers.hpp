/* ======================================================================================
 * Library       : pushk2pre3rdrop
 * Description   : PUSHK Archiver: representation-first compression filter 'rdrop'
 * Revision      : 0.2.1
 * Source        : https://github.com/vigatron/pushk2pre3rdrop
 * Disclaimer    : Provided "AS IS", without warranty.
 * License       : MIT
 * File          : src/mods/VHRDropLayers/VHRDropLayers.hpp
 * Content size  : 5390
 * Date / Time   : 01-01-2027 22:38:04
 * MD5           : f6c9fdadd0207b97f7b21881e69824c1
 * Notes         : MD5 = file content without header/footer
 * Encoding      : UTF-8
 * Author        : Viktor Glebov / V01G04A81
 * Copyright     : © 2027 Viktor Glebov
 * ========================[ BEGIN FILE CONTENT ]====================================== */
#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include "vhplatform.hpp"

#include "VHRDropSqueezeRange/VHRDropSqueezeRange.hpp"
#include "VHRDropLayer/VHRDropLayer.hpp"
#include "VHRDropMeta/VHRDropMeta.hpp"
#include "VHRDropPreMeta/VHRDropPreMeta.hpp"

/**
 * @brief RDROP processor building transformed data and transformation table.
 */
class VHRDropLayers
{
public:
    VHRDropLayers();

    /**
     * @brief Process all source blocks and build RDROP artifacts.
     * @param srcblock Source data bytes.
     * @param offs Start offset in bytes.
     * @param qwdt Block size in bytes.
     * @param bcnt Blocks count.
     * @param laysmax Maximum number of layers.
     * @param fmtver RDROP table format version (1 = std, 2 = fpga).
     * @param fnamelog Path to debug log file.
     * @return true on success.
     */
    verr Process(
        const std::vector<uint8_t> &srcblock,
        size_t offs,
        uint16_t qwdt,
        uint16_t bcnt,
        uint8_t laysmax,
        int fmtver,
        std::string fnamelog);

    /** @brief Get transformed data bytes. */
    std::vector<uint8_t> getResultBin();

    /** @brief Get assembled RDROP table bytes. */
    std::vector<uint8_t> getResultTbl();

    /** @brief Count topmost non-empty layers. */
    int nonEmptyLayersCount();

    /** @brief Generate meta and premeta arrays from current drop tables. */
    void GenerateMetaAndPremeta();

    /**
     * @brief Assemble serialized bytes of one layer.
     * @param ll Layer index.
     * @return Serialized layer bytes.
     */
    std::vector<uint8_t> AssembleLayer(int ll);

    /** @brief Assemble serialized RDROP table. */
    std::vector<uint8_t> AssembleTable(int fmtver);

    /** @brief Assemble serialized RDROP table in v2 (fpga) format. */
    std::vector<uint8_t> AssembleTableV2();

    /**
     * @brief Save each non-empty layer table to a separate binary file.
     * @param basefname Base file name prefix.
     * @return true on success.
     */
    bool SaveRDropLayersAsSingleFiles(std::string basefname);

    /**
     * @brief Write byte vector into binary file, creating parent directories.
     * @param filename Output file path.
     * @param data Bytes to write.
     * @return true on success.
     */
    bool writeVectorToFile(const std::string &filename,
                           const std::vector<uint8_t> &data);

private:
    std::vector<uint8_t> artefact_bin;
    std::vector<uint8_t> artefact_rtbl;
    uint16_t blocksize_ = 0;  ///< Block size used for current Process() call (v2 header)

    static constexpr int LAY_COUNT_MAX = 32;

    VHRDropPreMeta premeta[LAY_COUNT_MAX];
    VHRDropMeta meta[LAY_COUNT_MAX];
    VHRDropLayer droptbl[LAY_COUNT_MAX];

    /**
     * @brief Resolution (bit width) of one symbol value.
     * @param sym Symbol value.
     * @return Required bits count.
     */
    uint8_t misc_symreso(uint8_t sym);

    /**
     * @brief Maximum resolution across memory block.
     * @param ptr Block pointer.
     * @param len Block length.
     * @return Maximum bits count (at least 1).
     */
    uint8_t misc_blkreso(const uint8_t *ptr, uint16_t len);

    /** @brief Clear all layer drop tables. */
    void clear();

    /**
     * @brief Clamp requested layers count to valid range.
     * @param laysmax Requested maximum layers.
     * @return Effective layers count.
     */
    int ResolveLayerCount(uint8_t laysmax) const;

    /**
     * @brief Copy one cell from source buffer.
     * @param arrbin Source buffer.
     * @param celln Cell index.
     * @param cellwdt Cell width in bytes.
     * @return Cell bytes.
     */
    std::vector<uint8_t> ExtractCell(
        const std::vector<uint8_t> &arrbin,
        size_t offs,
        uint16_t celln,
        uint16_t cellwdt) const;

    /**
     * @brief Log cell squeeze statistics.
     * @param celln Cell index.
     * @param blk Squeeze range of the cell.
     */
    void LogCellSqueeze(int celln, VHRDropSqueezeRange &blk);

    /**
     * @brief Apply all layer drops for one cell.
     * @param celln Cell index.
     * @param arrcell Cell bytes (modified in place).
     * @param laycnt Layers count limit.
     */
    void ProcessCellLayers(std::vector<uint8_t> &arrcell, uint16_t celln, int laycnt);

    /**
     * @brief Process all cells and build transformed buffer.
     * @param arrbin Source data bytes.
     * @param cellwdt Cell width in bytes.
     * @param bcount Cells count.
     * @param laysmax Maximum number of layers.
     * @return Transformed buffer.
     */
    std::vector<uint8_t> ProcessBlocks(
        const std::vector<uint8_t> &arrbin,
        size_t offset,
        uint16_t cellwdt,
        uint16_t bcount,
        uint8_t laysmax);

    /**
     * @brief Log table header with layers count.
     * @param laycnt Layers count.
     */
    void DumpTableHeader(int laycnt);

    /**
     * @brief Log layer size statistics.
     * @param layn Layer index.
     * @param reso Layer resolution.
     */
    void DumpLayerStats(int layn, uint8_t reso);

    /**
     * @brief Log layer premeta and metadata.
     * @param layn Layer index.
     */
    void DumpLayerMeta(int layn);

    /**
     * @brief Log layer drop table.
     * @param layn Layer index.
     */
    void DumpLayerTable(int layn);

    /** @brief Dump all drop tables to log. */
    void DumpTable();
};
/* ========================[  END FILE CONTENT  ]========================
 * Library          : pushk2pre3rdrop
 * File             : src/mods/VHRDropLayers/VHRDropLayers.hpp
 * Revision         : 0.2.1
 * Content size     : 5390
 * Date / Time      : 01-01-2027 22:38:04
 * MD5              : f6c9fdadd0207b97f7b21881e69824c1
 * Copyright        : © 2027 Viktor Glebov
 * ====================================================================== */