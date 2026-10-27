// This file is AUTO GENERATED, DO NOT EDIT manually
/* beautify ignore:start */
let DL_AES_IIDX = [
    {name: "DL_AES_IIDX_INPUT_CONTEXT_READY", displayName: "AES interrupt index for input context ready to be written"},
    {name: "DL_AES_IIDX_SAVED_OUTPUT_CONTEXT_READY", displayName: "AES interrupt index for saved output context (tag/IV) available"},
    {name: "DL_AES_IIDX_INPUT_READY", displayName: "AES interrupt index indicating the engine can take more input"},
    {name: "DL_AES_IIDX_OUTPUT_READY", displayName: "AES interrupt index indicating the engine has available output data"},
    {name: "DL_AES_IIDX_DMA_INPUT_TRIGGER", displayName: "AES interrupt index for enabling DMA input request trigger event"},
    {name: "DL_AES_IIDX_DMA_OUTPUT_TRIGGER", displayName: "AES interrupt index for enabling DMA output request trigger event"},
]
let DL_AES_MODE = [
    {name: "DL_AES_MODE_ECB", displayName: "Electronic Codebook (ECB) mode"},
    {name: "DL_AES_MODE_CBC", displayName: "Cipher Block Chaining (CBC) mode"},
    {name: "DL_AES_MODE_CTR", displayName: "Counter (CTR) mode"},
    {name: "DL_AES_MODE_ICM", displayName: "Integer Counter Mode (ICM)"},
    {name: "DL_AES_MODE_CFB", displayName: "Cipher Feedback (CFB) mode"},
    {name: "DL_AES_MODE_OFB", displayName: "Output Feedback (OFB) mode"},
    {name: "DL_AES_MODE_CMAC", displayName: "Cipher-based message authentication code (CMAC)"},
    {name: "DL_AES_MODE_CBCMAC", displayName: "Cipher block chaining message authentication code (CBC-MAC) mode"},
    {name: "DL_AES_MODE_GCM_FORCE_ZERO", displayName: "Galois/Counter Mode (GCM) with GHASH (GHASH_H loaded and Y0-encrypted forced to 0)"},
    {name: "DL_AES_MODE_GCM_LOAD_HASH_KEY", displayName: "Galois/Counter Mode (GCM) with GHASH (H loaded Y0-encrypted calculated internally)"},
    {name: "DL_AES_MODE_GCM_AUTONOMOUS", displayName: "Galois/Counter Mode (GCM) with Autonomous GHASH (Both H and Y0-encrypted calculated internally)"},
    {name: "DL_AES_MODE_GCM_GHASH_ONLY", displayName: "Galois/Counter Mode GHASH only"},
    {name: "DL_AES_MODE_CCM", displayName: "Cipher block chaining, message authentication code (CCM) mode"},
]
let DL_AES_KEY_SIZE = [
    {name: "DL_AES_KEY_SIZE_128_BIT", displayName: "128-bit Key Size"},
    {name: "DL_AES_KEY_SIZE_256_BIT", displayName: "256-bit Key Size"},
]
let DL_AES_DIR = [
    {name: "DL_AES_DIR_ENCRYPT", displayName: "Encryption"},
    {name: "DL_AES_DIR_DECRYPT", displayName: "Decryption"},
]
let DL_AES_CTR_WIDTH = [
    {name: "DL_AES_CTR_WIDTH_32_BIT", displayName: "Counter (CTR) mode 32-bit counter"},
    {name: "DL_AES_CTR_WIDTH_64_BIT", displayName: "Counter (CTR) mode 64-bit counter"},
    {name: "DL_AES_CTR_WIDTH_96_BIT", displayName: "Counter (CTR) mode 96-bit counter"},
    {name: "DL_AES_CTR_WIDTH_128_BIT", displayName: "Counter (CTR) mode 128-bit counter"},
]
let DL_AES_FB_WIDTH = [
    {name: "DL_AES_FB_WIDTH_128", displayName: "AES FB WIDTH 128"},
]
let DL_AES_CCM_CTR_WIDTH = [
    {name: "DL_AES_CCM_CTR_WIDTH_2_BYTES", displayName: "Counter field width of 2 bytes (value of 1 stored in CCM-L)"},
    {name: "DL_AES_CCM_CTR_WIDTH_3_BYTES", displayName: "Counter field width of 3 bytes (value of 2 stored in CCM-L)"},
    {name: "DL_AES_CCM_CTR_WIDTH_4_BYTES", displayName: "Counter field width of 4 bytes (value of 3 stored in CCM-L)"},
    {name: "DL_AES_CCM_CTR_WIDTH_5_BYTES", displayName: "Counter field width of 5 bytes (value of 4 stored in CCM-L)"},
    {name: "DL_AES_CCM_CTR_WIDTH_6_BYTES", displayName: "Counter field width of 6 bytes (value of 5 stored in CCM-L)"},
    {name: "DL_AES_CCM_CTR_WIDTH_7_BYTES", displayName: "Counter field width of 7 bytes (value of 6 stored in CCM-L)"},
    {name: "DL_AES_CCM_CTR_WIDTH_8_BYTES", displayName: "Counter field width of 8 bytes (value of 7 stored in CCM-L)"},
]
let DL_AES_CCM_TAG_WIDTH = [
    {name: "DL_AES_CCM_TAG_WIDTH_1_BYTE", displayName: "Authentication field width of 1 byte (value of 0 stored in CCM-M)"},
    {name: "DL_AES_CCM_TAG_WIDTH_2_BYTES", displayName: "Authentication field width of 2 bytes (value of 1 stored in CCM-M)"},
    {name: "DL_AES_CCM_TAG_WIDTH_3_BYTES", displayName: "Authentication field width of 3 bytes (value of 2 stored in CCM-M)"},
    {name: "DL_AES_CCM_TAG_WIDTH_4_BYTES", displayName: "Authentication field width of 4 bytes (value of 3 stored in CCM-M)"},
    {name: "DL_AES_CCM_TAG_WIDTH_5_BYTES", displayName: "Authentication field width of 5 bytes (value of 4 stored in CCM-M)"},
    {name: "DL_AES_CCM_TAG_WIDTH_6_BYTES", displayName: "Authentication field width of 6 bytes (value of 5 stored in CCM-M)"},
    {name: "DL_AES_CCM_TAG_WIDTH_7_BYTES", displayName: "Authentication field width of 7 bytes (value of 6 stored in CCM-M)"},
    {name: "DL_AES_CCM_TAG_WIDTH_8_BYTES", displayName: "Authentication field width of 8 bytes (value of 7 stored in CCM-M)"},
]
let DL_AES_STATUS = [
    {name: "DL_AES_STATUS_SUCCESS", displayName: "Operation was successful"},
    {name: "DL_AES_STATUS_UNALIGNED_ACCESS", displayName: "Operation was not performed because address was unaligned"},
]
let DL_AES_INTERRUPT = [
    {name: "DL_AES_INTERRUPT_OUTPUT_READY", displayName: "AES Output Ready interrupt"},
    {name: "DL_AES_INTERRUPT_INPUT_READY", displayName: "AES Input Ready interrupt"},
    {name: "DL_AES_INTERRUPT_SAVED_OUTPUT_CONTEXT_READY", displayName: "AES Saved Context Ready interrupt"},
    {name: "DL_AES_INTERRUPT_INPUT_CONTEXT_READY", displayName: "AES Context Ready interrupt"},
]
let DL_AES_EVENT = [
    {name: "DL_AES_EVENT_DMA_DATA_INPUT_TRIGGER", displayName: "DMA Trigger Event used to request the DMA write to DATAIN"},
    {name: "DL_AES_EVENT_DMA_DATA_OUTPUT_TRIGGER", displayName: "DMA Trigger Event used to request the DMA read from DATAOUT"},
]
module.exports = {
    DL_AES_IIDX,
    DL_AES_MODE,
    DL_AES_KEY_SIZE,
    DL_AES_DIR,
    DL_AES_CTR_WIDTH,
    DL_AES_FB_WIDTH,
    DL_AES_CCM_CTR_WIDTH,
    DL_AES_CCM_TAG_WIDTH,
    DL_AES_STATUS,
    DL_AES_INTERRUPT,
    DL_AES_EVENT,
}
/* beautify ignore:end */