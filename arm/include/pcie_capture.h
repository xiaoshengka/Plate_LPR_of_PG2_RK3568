#ifndef PCIE_CAPTURE_H
#define PCIE_CAPTURE_H

#include <atomic>
#include <cstdint>
#include <pthread.h>
#include <sys/ioctl.h>
#include <sys/types.h>

// --- Driver ABI Macros ---
#define TYPE 'S'
#define PCI_READ_DATA_CMD       _IOWR(TYPE,  0, int)
#define PCI_MAP_ADDR_CMD        _IOWR(TYPE,  2, int)
#define PCI_MAP_BAR0_CMD        _IOWR(TYPE, 10, int)
#define PCI_SET_CONFIG          _IOWR(TYPE, 11, int)

#define MAX_BLOCK_SIZE 1024
typedef struct _BAR_INFO_ { unsigned long bar_base; unsigned long bar_len; } BAR_BASE_INFO;
typedef struct _CAP_INFO_ { unsigned char flag, id, addr_offset, next_offset; } CAP_INFO;
typedef struct _CAP_LIST_ { unsigned char cap_status, cap_error; CAP_INFO cap_buf[256]; } CAP_LIST;
typedef struct _PCI_INFO_ {
    unsigned int vendor_id, device_id, cmd_reg, status_reg, revision_id, class_prog, class_device;
    BAR_BASE_INFO bar[6];
    unsigned int min_gnt, max_lat, link_speed, link_width, mps, mrrs;
    unsigned int data[1024];
} PCI_DEVICE_INFO;
typedef struct _LOAD_DATA_ { unsigned int num_words, block_words[MAX_BLOCK_SIZE]; } LOAD_DATA_INFO;
typedef struct _PCI_LOAD_ {
    unsigned char link_status; unsigned int crc; unsigned char axi_direction, load_status;
    unsigned int total_num_words; LOAD_DATA_INFO data_block;
} PCI_LOAD_INFO;
typedef struct _COMMAND_ {
    unsigned char w_r, step; unsigned int addr, data, cnt, delay;
    PCI_DEVICE_INFO get_pci_dev_info; CAP_LIST cap_info; PCI_LOAD_INFO load_info;
} COMMAND_OPERATION;
typedef struct _DMA_DATA_ { unsigned char read_buf[4096], write_buf[4096]; } DMA_DATA;
typedef struct _DMA_OPERATION_ {
    unsigned int current_len, offset_addr, cmd; DMA_DATA data;
} DMA_OPERATION;

class PcieCapture {
public:
    PcieCapture();
    ~PcieCapture();

    bool open_device();
    bool start();
    void stop();

    const uint8_t* get_latest_frame(uint64_t* out_id) const;

    static constexpr int FPGA_WIDTH = 1280;
    static constexpr int FPGA_HEIGHT = 720;
    static constexpr int FRAME_BYTES = FPGA_WIDTH * FPGA_HEIGHT * 2; // RGB565

private:
    static void* thread_entry(void* self);
    void run_loop();

    int dev_fd_ = -1;
    void* zero_copy_buf_ = nullptr;

    COMMAND_OPERATION cmd_op_{};
    DMA_OPERATION dma_op_{};

    pthread_t tid_ = 0;
    std::atomic<bool> running_{false};

    std::atomic<const uint8_t*> latest_ptr_{nullptr};
    std::atomic<uint64_t> latest_id_{0};

    // ===== 防撕裂稳定缓冲 =====
    // 把 DMA 区里 FPGA 已完成的数据搬到 CPU 私有的稳定缓冲，
    // 让消费者(显示/AI 线程)读取的不是 FPGA 正在写入的内存。
    uint8_t* stable_bufs_[2] = {nullptr, nullptr};
    int next_write_idx_ = 0;
};

#endif