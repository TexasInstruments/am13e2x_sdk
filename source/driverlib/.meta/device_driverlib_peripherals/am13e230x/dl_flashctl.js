// This file is AUTO GENERATED, DO NOT EDIT manually
/* beautify ignore:start */
let DL_FLASHCTL_COMMAND_SIZE = [
    {name: "DL_FLASHCTL_COMMAND_SIZE_ONE_WORD", displayName: "Flash Command size is one word"},
    {name: "DL_FLASHCTL_COMMAND_SIZE_TWO_WORDS", displayName: "Flash Command size is two words"},
    {name: "DL_FLASHCTL_COMMAND_SIZE_FOUR_WORDS", displayName: "Flash Command size is four words"},
    {name: "DL_FLASHCTL_COMMAND_SIZE_EIGHT_WORDS", displayName: "Flash Command size is eight words"},
    {name: "DL_FLASHCTL_COMMAND_SIZE_SECTOR", displayName: "Flash Command size is a sector"},
    {name: "DL_FLASHCTL_COMMAND_SIZE_BANK", displayName: "Flash Command size is a bank"},
]
let DL_FLASHCTL_REGION_SELECT = [
    {name: "DL_FLASHCTL_REGION_SELECT_MAIN", displayName: "Flash Region Select Main"},
    {name: "DL_FLASHCTL_REGION_SELECT_NONMAIN", displayName: "Flash Region Select Non-Main"},
]
let DL_FLASHCTL_BANK_SELECT = [
    {name: "DL_FLASHCTL_BANK_SELECT_0", displayName: "Bank 0"},
    {name: "DL_FLASHCTL_BANK_SELECT_1", displayName: "Bank 1"},
]
let DL_FLASHCTL_FAIL_TYPE = [
    {name: "DL_FLASHCTL_FAIL_TYPE_NO_FAILURE", displayName: "Flash Command did not fail during execution"},
    {name: "DL_FLASHCTL_FAIL_TYPE_WRITE_ERASE_PROTECT", displayName: "Flash Command failed due to write/erase protect sector violation"},
    {name: "DL_FLASHCTL_FAIL_TYPE_VERIFY_ERROR", displayName: "Flash Command failed due to verify error"},
    {name: "DL_FLASHCTL_FAIL_TYPE_ILLEGAL_ADDRESS", displayName: "Flash Command failed due to the use of an illegal address"},
    {name: "DL_FLASHCTL_FAIL_TYPE_WRONG_BANK_MODE", displayName: "Flash Command failed because a bank has been set to a mode other than READ"},
    {name: "DL_FLASHCTL_FAIL_TYPE_MISCELLANEOUS", displayName: "Flash Command failed due to an undefined error"},
]
let DL_FLASHCTL_COMMAND_STATUS = [
    {name: "DL_FLASHCTL_COMMAND_STATUS_PASSED", displayName: "Flash Command passed"},
    {name: "DL_FLASHCTL_COMMAND_STATUS_FAILED", displayName: "Flash Command failed"},
    {name: "DL_FLASHCTL_COMMAND_STATUS_IN_PROGRESS", displayName: "Flash Command is still in progress"},
]
let DL_FLASHCTL_IIDX = [
    {name: "DL_FLASHCTL_IIDX_DONE", displayName: "DONE Interrupt Pending"},
]
let DL_FLASHCTL_INTERRUPT = [
    {name: "DL_FLASHCTL_INTERRUPT_DONE", displayName: "Flash Command execution has completed"},
]
let DL_FLASHCTL_COMMAND_TYPE = [
    {name: "DL_FLASHCTL_COMMAND_TYPE_NO_OPERATION", displayName: "No Operation Flash Command"},
    {name: "DL_FLASHCTL_COMMAND_TYPE_PROGRAM", displayName: "Program Command Type"},
    {name: "DL_FLASHCTL_COMMAND_TYPE_ERASE", displayName: "Erase Command Type"},
    {name: "DL_FLASHCTL_COMMAND_TYPE_READ_VERIFY", displayName: "Read-Verify Command Type"},
    {name: "DL_FLASHCTL_COMMAND_TYPE_BLANK_VERIFY", displayName: "Blank Verify Command Type"},
    {name: "DL_FLASHCTL_COMMAND_TYPE_MODE_CHANGE", displayName: "Mode Change Command Type"},
    {name: "DL_FLASHCTL_COMMAND_TYPE_CLEAR_STATUS", displayName: "Clear Status Command Type"},
]
module.exports = {
    DL_FLASHCTL_COMMAND_SIZE,
    DL_FLASHCTL_REGION_SELECT,
    DL_FLASHCTL_BANK_SELECT,
    DL_FLASHCTL_FAIL_TYPE,
    DL_FLASHCTL_COMMAND_STATUS,
    DL_FLASHCTL_IIDX,
    DL_FLASHCTL_INTERRUPT,
    DL_FLASHCTL_COMMAND_TYPE,
}
/* beautify ignore:end */