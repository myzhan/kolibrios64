# NEC 小主机的 USB 输入与 DisplayPort 4K 验证

适配目标为使用 Core i3-9100T、DisplayPort 直连 4K 屏和 USB 键鼠的 NEC 小主机。按 PCI 类别、控制器能力和固件提供的显示模式探测，无需指定 NEC 型号。以下公开配置用来确定测试范围。主板选件和设备 ID 仍以每台机器实际枚举的结果为准。

当内核检测到可管理的 4 GiB 及以上物理页时，HWPROBE 首行会在 CPU 在线数量后显示内核管理的总内存，单位为 MiB。此值包含高、低地址两部分。固件保留区、显示帧缓冲等空间不计入，因此可小于内存条标称容量。拍照时请保留首行和显示输出行。

## 硬件依据

- [Intel Core i3-9100T 规格](https://www.intel.com/content/www/us/en/products/sku/134871/intel-core-i39100t-processor-6m-cache-up-to-3-70-ghz/specifications.html)列出四核四线程、3.1 至 3.7 GHz、35 W 和 UHD Graphics 630。处理器的 DP 输出上限为 4096×2304 @ 60 Hz。固件未必开放全部模式。
- [NEC MKL31/C-5 规格](https://support.nec-lavie.jp/navigate/support/productsearch/bizpc/201907/MKL31C5/spec.html)列出 B360、两个 DDR4 SO-DIMM 插槽、千兆网络、HD Audio、DP 和 HDMI。此配置有前后 USB 3.x 插口，不能用它推断其他机器的插口数量和速率。
- [NEC Mate MC-6 系列规格](https://www.nec-lavie.jp/navigate/direct/tmd/bpc/201q/mate/spec/mc-6.html)中 i3 配置使用 B360，系列还包括 Q370 选项。无线和存储配置有差异。DP 支持 3840×2160 和 4096×2160，转接 DVI 时有限制。

## 构建

在仓库根目录执行以下命令即可生成并检查唯一的 Ventoy 镜像 `build/fasm2/KolibriOS64.img`。开发和回归测试使用 `./build_fasm2.sh --no-image`，无需重新打包。

```sh
./build_fasm2.sh
python3 -B tests/stage2-desktop/check-ventoy-image.py
```

启动后直接进入桌面。需要硬件报告时按 Win+R，输入 `term --exec /programs/hwprobe.bin --audio`。没有 EDID 时如需优先尝试 4K，可在构建时设置 `K64_GOP_4K=1`。

引导器按以下顺序选择用来匹配固件模式的分辨率。

1. CTA 视频格式首选列表（VFPDB）中第一个能解析的逐行模式。
2. EDID 基础块的首个详细时序。
3. DisplayID 扩展中标为首选的逐行详细时序，即使它位于 CTA 块之后。
4. CTA 原生详细时序或能识别的逐行视频格式。
5. DisplayID 中首个可用的未标记逐行详细时序。

当屏幕在基础块给出兼容的 1080p 时序、在首选列表中先列出 4K 时，引导器会优先尝试固件提供的 4K 模式。参照 [edid-decode 对短视频引用的解码](https://github.com/gjasny/v4l-utils/blob/master/utils/edid-decode/parse-cta-block.cpp)和 [Linux DRM 的 CTA 模式表](https://github.com/torvalds/linux/blob/master/drivers/gpu/drm/drm_edid.c)，当前支持 VIC 16、31、93–107、111–112、114–120 和前 16 个详细时序引用。隔行时序仍占用它自己的序号。遇到损坏的 CTA 块后，停止为后续详细时序编号，避免把引用指向错误的模式。对 145 至 160 的引用按线序统计 Type VII 视频时序块与 Type X 的每个描述符，支持跨扩展向前引用。按 [edid-decode 的 DisplayID 解析规则](https://github.com/gjasny/v4l-utils/blob/master/utils/edid-decode/parse-displayid-block.cpp)跳过隔行和标记 4:2:0 的记录，保留编号。未解析 Type VIII 和 RID 引用。模式编号仅用于选择宽高，实际刷新率由固件决定。

[引导器](../kernel/boot/bootx64.asm)读取 DisplayID 1.x 的 Type I 和 2.x 的 Type VII 标准 20 字节记录。外层 EDID 和内层 DisplayID 校验都必须通过，块边界异常时丢弃整个扩展。根据 [Linux DRM 的时序解码](https://github.com/torvalds/linux/blob/master/drivers/gpu/drm/drm_edid.c)和 [edid-decode 对时序标志的处理](https://github.com/gjasny/v4l-utils/blob/master/utils/edid-decode/parse-displayid-block.cpp)，Type VII 修订 2 的最高标志位表示 YCbCr 4:2:0。引导器跳过带此标志的修订 2 记录。当前只用宽高选择已有的 RGB GOP 模式。

没有可用时序且启用 K64_GOP_4K 时，先尝试固件提供的 3840×2160 模式。设置失败后继续回退。该选项不会强制新的 DP 时序。当前用 UEFI GOP 帧缓冲，内核可在保留原时序的条件下重新训练已识别的 DP 链路。冷启动自主设定新模式和刷新率切换仍未实现。内核在外接 DP 链路稳定后自动探测显示器音频。打开 VMODE，按 F7 开关音频，按 F8 试听。

## 显示性能

VMODE 的 F11 打开[帧耗时页面](DISPLAY-PERFORMANCE.md)。它分别报告合成、帧缓冲提交、拖动位置采样至提交的耗时和连续拖动的帧间隔，便于定位卡顿阶段。在 F11 中按两次 Tab 打开 [Window uploads](DISPLAY-PERFORMANCE.md#定位应用提交耗时)，查看应用写入窗口前后的耗时、写入量及实际参与的辅助核数量。按空格刷新快照。GOP 默认软件节拍为 60 Hz。已识别的 DP 输出使用实际管线帧号和标称周期。

## 字体

标准镜像在 3840×2160 及以上的原生桌面默认加载 `/FONTS/UHD` 内的[灰度字形](../user/charsets/fonts/UI-COVERAGE.md)。终端、Files、Eolite、KFM、KFM2 和 KFar 的普通文本使用 8×16 英文与 16×16 中文。运行、系统面板、网络配置和 VMODE 的英文使用相同的单格字形。使用自有字库的控件、紧凑字体和桌面装饰仍可能显示点阵。缺少字库时保留原绘制路径。

## 有线网络

有线网卡默认读取 `user/settings/network.ini`。网线接通后自动通过 DHCP 获取 IPv4、网关和 DNS，不需要打开 Network Devices。等待租约时不使用模拟器的 10.0.2.15。每轮无应答或被拒后间隔 4、8、16、32 秒继续请求，最长等 60 秒。等待时重新接通网线会取消退避。手工应用静态配置后停止自动请求。只有需要固定地址的隔离网络测试使用 `tests/stage2-desktop/network-static.ini`。

## 桌面分辨率

HWPROBE 中 Output 是物理输出，Desktop 是桌面实际绘制的分辨率。已识别的 Coffee Lake DP 主平面在启动应用前自动匹配屏幕。以 3840×2160 输出为例，桌面也应为 3840×2160。画布每行 15,360 字节，固件的物理行距可以更大。分配两个画布后预计剩余不足 64 MiB、超出支持尺寸或分配失败时沿用 1024×768。

原生 BGRX、RGBX 在满足行距和地址对齐条件时均可用多核 SSE2 更新。VMODE 的 F12 可试用同步翻页。出现 `CPU copy only` 表示当前像素顺序或行距需要 CPU 复制。B 键只对可直接复制的表面提供 GPU 复制试用。[翻页和复制引擎条件](DISPLAY-PERFORMANCE.md#coffee-lake-主平面同步翻页)

按 Win+R 输入 `vmode` 并回车打开 Video Mode。F6 在匹配输出和恢复 1024×768 之间切换。自动匹配只改变桌面绘制尺寸，保留固件已设置的 DP 时序。

原生 4K 启动后，28 像素高的任务栏默认占据第 2132 至 2159 行，左右贴边。驱动读取 [PIPESRC](https://codebrowser.dev/linux/linux/drivers/gpu/drm/i915/display/intel_display_regs.h.html#394) 和 [PLANE_POS](https://codebrowser.dev/linux/linux/drivers/gpu/drm/i915/display/skl_universal_plane_regs.h.html#112)。若主平面底部超出管线源区域，任务栏、最大化工作区和指针按实际可见行数布局。该调整保留原生画布和完整壁纸。

标准箭头贴近底边或右边时会向屏幕内侧展开。箭尖仍然指向实际点击的像素，包括最后一行和最右下角。进入边缘时由桌面合成器绘制，回到屏内后恢复可用的硬件光标。应用自定义光标保留原热点和方向。

显示器内部的裁切可能无法从核显寄存器读出。若底部连指针和任务栏一起消失，按 Win+R 输入 `vmode`，回车后保持原生 Fit 模式。无需移动鼠标。

1. 反复按 **Page Up**，每次将任务栏和指针下界上移 32 像素，直到任务栏完整出现。**Page Down** 向下移动 32 像素。
2. 用 **↑** 和 **↓** 每次微调 1 像素，使任务栏贴紧可见底边。Bottom 显示当前可用行数。左右两侧和壁纸仍按原生尺寸显示。
3. **Home** 恢复完整高度。若能看清箭头尖端，也可以将箭尖停在最后一行可见像素上，按 **End** 将该行设为底边。

校准范围限于屏幕底部四分之一，仅对当前会话有效。切换分辨率时暂不应用，返回原生 Fit 时重新生效。**F10** 仍可手动切换到四周留白的 Inset panel。

在 VMODE 按 F9 或点右侧按钮切到 Safe Area，再按一次恢复 Fit。Safe Area 给每边留出 5% 黑边，便于判断屏幕边缘是否被裁掉。Ctrl+Alt+F9 仍可循环切换 Fit、Fill、Safe Area。

## Coffee Lake 显示链路

内核按 [i915 的 Coffee Lake S、H、U 设备表](https://github.com/torvalds/linux/blob/v6.6/include/drm/i915_pciids.h)检查集显。仅在固件已经通过外接 DP 单流输出，并且线性主平面的地址、像素排列、行距和尺寸与 GOP 一致时启用。端口范围为 DDI B、C、D。保留原有模式、时钟、地址映射和链路训练结果。固件选择了其他输出或配置无法确认时继续使用普通 GOP。

照片中的 `8086:3E91` 是 PCI 厂商和设备编号。前者代表 Intel，后者在 [i3-9100T 规格表](https://www.intel.com/content/www/us/en/products/sku/134871/intel-core-i39100t-processor-6m-cache-up-to-3-70-ghz/specifications.html) 中对应 UHD Graphics 630。可在原生 4K 桌面打开 VMODE 查看光标状态。将鼠标移到壁纸上，等片刻再打开窗口。读回已生效的光标地址后显示 `Cursor: Intel hardware`。显示 `Cursor: software` 时由 CPU 绘制指针。

在 VMODE 查看 `Framebuffer: PAT WC` 可确认内核为帧缓冲选择了写合并。驱动在启动其他核心前检查 Coffee Lake 设备、可预取的 BAR2、帧缓冲边界和两处页表映射。按 [Intel 手册的 PAT 规则](https://cdrdv2-public.intel.com/874240/325462-090-sdm-vol-1-2abcd-3abcd-4.pdf#page=3638)在各核心配置同一个槽位，保留 MTRR 设置。画面写入可合并成较大的内存事务，帧末使用 SFENCE。硬件的最终内存类型还受 MTRR 影响。检查未通过时使用原有映射，显示 `Framebuffer: default`。

驱动参照 [i915 光标寄存器](https://github.com/torvalds/linux/blob/v6.12/drivers/gpu/drm/i915/display/intel_cursor_regs.h)和[更新顺序](https://github.com/torvalds/linux/blob/v6.12/drivers/gpu/drm/i915/display/intel_cursor.c#L680-L715)，仅在固件保留了空闲光标平面、足够的显示缓冲和水位配置，且 GOP 画面末尾有至少 16 KiB 页对齐空间时，才尝试显示 64×64 ARGB 默认箭头。驱动保留原有显存映射和水位。自定义指针、缩放、Safe Area 及硬件回读异常均使用软件路径。窗口合成仍由 CPU 执行，原生 BGRX 路径按变化范围用 SSE2 比较像素。

驱动按 [Gen9 显示寄存器](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/i915_reg.h)读取链路时钟、M/N 及水平和垂直总周期，计算标称刷新率。桌面有改动时，硬件帧号变化可提前触发一次提交。计数停滞仍有定时更新，电源或输出关闭后退回 GOP 定时路径。此机制不保证垂直消隐期间完成拷贝。

内核通过 [AUX 控制器](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/display/intel_dp_aux.c)读取 [DPCD](https://github.com/torvalds/linux/blob/v6.6/include/drm/display/drm_dp.h) 接收能力、当前配置及各通道锁定和对齐状态。显示链路和音频 EDID 共用固件指定的 AUX 通道。定期读取 [SPT/CNP 热插拔状态](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/display/intel_hotplug_irq.c)。仅在先前确认收发两端时钟、通道和帧格式一致，HPD 有效且使用 8b/10b 后才启用恢复写入。

固件刚交接时，若核显、显存孔径和寄存器页均已通过检查，但还没有符合条件的 DP 管线，内核撤销临时映射并继续使用 GOP。在后续桌面轮询中依次间隔 0.1、0.25、0.5、1、2、4、8、16、32 秒重查，每次核对 PCI、BAR、显存布局和时钟。最多重试 9 次，按实际执行时间累计约 63.85 秒，调度延迟会延长这一时间。设备不再符合条件或映射不完整会提前停止。首次找到管线前不发 AUX 请求。超过上述窗口仍未识别的设备继续使用 GOP。

接收端完整返回的速率或通道配置与缓存不符时，内核重新核对当前显示管线。源端确已变化时，重新读取该链路的 DPCD 和锁定状态。只有接收端报告变化时不会直接采信新速率。无法验证源端时撤销旧训练许可，待后续轮询重新确认。此路径沿用固件时序，不会主动切换显示模式。QEMU 模拟 8086:3E91 的延迟上电、时钟锁定、4K60 与 4K30 互换以及掉锁恢复，检查无训练写入和音频可用条件。真机等待链路的原因仍未确定。

启动时从核显 PCI [ASLS](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/intel_pci_config.h#L95) 获取 [OpRegion](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/display/intel_opregion.c#L904-L950)。只读取低 4 GiB 的 ACPI NVS 或可回收区域。优先检查外置 VBT，支持 2.0 绝对地址和 2.1 以后版本的相对偏移，再检查内置表。核对签名、长度和校验和后，从 [BDB 子设备](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/display/intel_vbt_defs.h#L371-L480)解析外接 DP B、C、D 的 [AUX 映射](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/display/intel_bios.c#L3276-L3321)。热插拔检测、信号驱动和 HDA 引脚仍对应物理端口。没有有效表时沿用同名通道。表内出现通道争用、同一端口多种映射或未支持的通道时，停用受影响端口的 AUX 访问，保留固件画面。

每轮接收端采样先[预读一次 DPCD_REV](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/display/drm_dp_helper.c#L580-L603)，丢弃可能过时的首字节。整轮采样共享一次额外的硬件重试。对已结束的事务，[超时后直接重试，接收错误等待 400 微秒](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/display/intel_dp_aux.c#L291-L329)。忙碌的控制器、拒绝或短回复不会触发这次重试。训练写入和 EDID 的 I²C 指针操作不使用该机制。未读全通道状态时，驱动不据此发起重新训练。

如果首次探测或空闲状态下的周期采样仍遇到控制器忙、超时、接收错误或延迟回复耗尽，驱动会在 2 个时钟节拍（约 20 毫秒）后重新采样一次。初次探测必须读到完整锁定状态才能启用音频。播放期间，仅当上一轮锁定配置与已核对的链路配置相同，热插拔信号仍有效且音频引脚和时钟仍匹配时，原播放流能继续等待至多 4 个节拍。复查失败、拔线或明确拒绝都会使旧链路失效。复查不会延长等待时间。此项在 QEMU 中验证了队列和 DMA 状态，尚未确认 NEC8 首次启动等待链路的原因。

VMODE 的第一行分别显示 DP 端口和 AUX 控制器，例如 `Intel DP-B   Pipe A   8 bpc   AUX C`。链路速率之后的 `Retry 1` 表示最近一轮采样用过额外重试。错误行可区分无路由、忙碌、超时、接收错误、延迟回复耗尽、拒绝、格式错误和控制器未完成。这里显示的是 DPCD 采样结果。音频的 EDID、编解码器及播放状态仍见 F7。

QEMU 用模拟固件互换 B、C 的 AUX 通道，核对 DPCD 读写和音频 EDID 请求的寄存器地址。尚未取得 NEC8 实机的 VBT，无法据此判断该机的布线或确认 DP 出声。

重连或持续失锁时，按 [i915 的链路训练流程](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/display/intel_dp_link_training.c)和 [DDI 控制顺序](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/display/intel_ddi.c)，保留固件配置的时序和通道数，写入接收端链路参数，执行时钟恢复、通道均衡及锁定复查。各通道共用发送电平，根据接收端请求选择固件已编程的[电平表](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/display/intel_ddi_buf_trans.c)条目。连续三次训练失败后，若 HPD 保持连接，按 5、10、20、30 秒的间隔重试，此后每 30 秒一次。等待期间仍每秒采样，若链路自己恢复锁定，立即结束等待并保留当前配置。到期也要重新核对接收端能力、通道状态和发送端配置。拔线后清除重试记录。失败时恢复发送端寄存器，无法保证更换成不支持原时序的显示器后有图像。

HWPROBE 的 Output 一行显示端口和标称刷新率，例如 `DP-B 60.000Hz`。Desktop 行的 `540MHz x4` 表示四条通道的链路符号时钟。后缀 `OK` 表示已锁定，`OFFLINE` 表示拔线，`CHECKING` 表示正在检测或训练，`RESTORED` 表示重训成功，`FAILED` 表示恢复失败。VMODE 显示管线、色深、帧号和训练阶段。

DP 声音探测支持 [HF-EEODB 扩展计数](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/drm_edid.c#L4932-L4956)。当基础块只公布一个扩展、首个 CTA 数据块另行给出实际数量时，驱动会继续读取后面的音频描述。覆盖值须非零且只出现一次，所在的第一个扩展块必须通过校验和与边界检查。此规则也允许缩短读取范围。

## 声卡诊断

自动报告可能早于 DP 声音首次探测。HWPROBE 最多等待 25 次，每次 50 毫秒，再显示结果。未就绪时，DP 状态后的三个字母依次表示自动启动仍待处理（A）、驱动已观测到热插拔信号（H）和已验证链路参数（L）。大写表示是，小写表示否。冒号后是 HDA 编解码器地址位图，按十六进制显示。报告只读，保留用户手工关闭的状态。AUTO 字段单独表示模拟插孔自动检测。

[板载模拟音频适配与测试](NEC8-AUDIO.md)列出控制器、输出切换、录音选源、测试命令及实机待验项。

在终端运行 `/programs/hwprobe.bin --audio`。该选项触发与正常播放相同的 PCM 初始化，不播放声音或占用录音流。普通 `hwprobe` 保持只读。HDA 行显示编解码器厂商和设备号、地址 CAD、主输出 OUT、耳机 HP 和额外线路输出 LINE 的十六进制节点编号。节点 00 表示没有单独配置该引脚。AUTO 是自动切换掩码，01 为主输出，02 为耳机，04 为附加线路输出，00 表示没有已确认的自动切换结果。主输出可能是线路输出。该行不能证明实际扬声器已经发声。

### DP 独立播放与镜像

Cannon Point 播放沿用原版 `intel_hda` 的流复位间隔。驱动在每个复位边沿后用 WALLCLK 等待约 3 微秒，启动时用 SSYNC 暂停当前输出流的链路发送，等待 RUN 与 FIFO 就绪后释放。描述符和 FIFO 错误在停流前采样。F8 报错时记录整行。以 `F8  BDL error #1 -9 0010` 为例，表示提交第 1 块时发生描述符错误，返回值为 -9，控制字节为 00，状态字节为 10。查询队列时发生的错误使用最后提交的块号。系统调用 220 的操作 5 从低到高依次返回阶段、SD_STS、SD_CTL 低字节，写入成功后清零。

在 VMODE 的 F7 行可以区分显示供电、管线、HPD、通道锁定、EDID、帧计数器、编解码器、电源和音频路由问题。HWPROBE 使用短码。状态查询只读缓存，原有链路探测与播放仍由驱动执行。即使启动报告相同，实际等待原因也可能不同。

适用范围为 00:1f.3 的 Cannon Point 控制器（`8086:a348` 或 `8086:9dc8`）、Intel `8086:280b` 显示音频 codec 和已识别并锁定的 Coffee Lake 外接 DP 单流链路。播放格式为 48 kHz、16 位双声道 PCM。暂不支持 MST。

启动时，如果地址 2 尚未上报，驱动会先检查显示电源域、外接 DP 链路和接收端锁定状态。条件满足且固件未持有唤醒位时，驱动按 [i915 的显示音频唤醒顺序](https://codebrowser.dev/linux/linux/drivers/gpu/drm/i915/display/intel_audio.c.html#1087)，在[控制器原有的复位过程](https://codebrowser.dev/linux/linux/sound/hda/controllers/intel.c.html#549)中临时置位 `HSW_AUD_CHICKENBIT[15]`。读取设备状态或复位超时后清除此位。如果显示电源域已关闭，则等供电恢复再清理。驱动保留固件的电源配置。此路径已在模拟寄存器上验证，NEC 实机显示 WAIT 的原因尚未确认。

如果控制器复位时只检测到模拟声卡，驱动会在后续连接 DP 音频时检查地址 2 的状态变化，读取并核对显示音频设备号。仅在收到 `8086:280b` 时记住该地址。此过程保留模拟输出和播放者，不复位控制器。它能处理显示音频延迟上报，无法唤醒从未响应的设备。

- 外接 DP 锁定后，桌面自动探测音频能力。显示器支持时，模拟 HDA 和 DP 共用播放流，耳机或机身扬声器也可能同时出声。需要只在本机播放时可在 VMODE 按 F7 关闭 DP，拔插不会撤销手动关闭。再次按 F7 或主动试听可重新开启，重启后恢复自动探测。模拟插孔切换和录音独立运行。
- HWPROBE 报告显示查询时的 DP 音频状态。看到 WAIT 或 SYNC 时可打开 VMODE 查看实时状态。选择显示器的 DP 音源，确认显示器有扬声器或耳机输出。将音量调低，按 F8 或点击试听按钮，先听左声道再听右声道。再次按 F8 可取消。试听使用 750 Hz 短音，峰值为满幅的 1/8，保留系统音量和静音设置。开机不播放测试音。
- 试听只能确认送出的声道顺序。镜像时要从显示器扬声器或显示器耳机孔确认声音来源。没有 PCM 能力、链路断开或播放设备被占用时，面板会提示检查或重试。
- 只有显示音频 codec 或所有模拟 HDA 路由初始化失败时，首次初始化 PCM 自动探测 DP。HWPROBE 显示 `8086:280b` 和实际 CAD，OUT、HP、LINE、AUTO 均为 00。独立播放使用流标签 3，避开模拟初始化可能已设置的标签 1。此时不轮询模拟插孔，麦克风和线路录音启动均返回 `ENOENT`。
- 纯数字模式下，F7 关闭或拔线会停止 DMA、释放播放者并丢弃旧队列。手动关闭后可按 F7 开启或按 F8 试听。拔线后重新连接会自动探测，应用可重新提交音频，已中断的曲目不会自动续播。

| VMODE 状态和系统调用 220 查询值 | 纯数字模式下的 PCM 查询及写入 |
| --- | --- |
| off（0） | 返回 `ENOENT` |
| waiting for link（1） | 链路不可用时返回 `ENOENT`，链路有效、扫描 EDID 时返回 `EBUSY` |
| syncing（2） | 等待下一帧，返回 `EBUSY` |
| stereo 48 kHz（3） | 已回读转换器格式、数字使能、流标签和引脚控制，可排队播放，实际声音仍需听测 |
| no PCM in EDID（4）或 HDA unavailable（5） | 重试期间返回 `EBUSY`，用尽次数后分别返回 `ENOENT` 或 `EIO` |

`EBUSY` 期间不复制样本、不占用播放流。直接写入的程序应保留原缓冲区，等待一个节拍再重试。Infinity 在混音前查询待播块数，PlayNote 在写入时重试。

当固件显示正常但驱动没有重训权限时，音频可单独使用已验证的 DPCD 速率、通道数、锁定和对齐状态。启用前再次读取链路，不因音频请求写入训练参数。本次显示会话内一旦观测到 HPD 高电平，随后降为低电平就停用音频。HPD 始终不可用时，依靠周期性 AUX 复查发现断开，可能延迟约一秒。

驱动通过 I²C-over-AUX 校验 EDID 基础块，按声明的扩展数量顺序读取，最多检查 255 个扩展。块 0 和 1 直接向地址 `0x50` 写入偏移。块 2 起先向 `0x30` 写入段号。每个节拍最多处理一块中的八次数据读取，每次最多 16 字节。

按 [DRM 的地址阶段与 STOP 请求](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/display/drm_dp_helper.c#L1735-L1788)，通常先用三字节 AUX 请求选择地址，在数据传输中保持总线，最后按当前地址和方向发 STOP。显示器拒绝独立地址请求时，下一轮改用把地址和数据合在一起的请求。重新扫描时恢复标准时序。

写段号或偏移时，若显示器返回 I²C DEFER 或[已写字节数](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/display/intel_dp_aux.c#L425-L450)为零，改为[查询写入状态](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/display/drm_dp_helper.c#L1484-L1495)，避免重复写入。每个 I²C 请求[最多重试七次](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/display/drm_dp_helper.c#L1644-L1669)，有延迟时提前结束本节拍的数据读取。QEMU 的 `CFL-DDC-OK` 核对第 7 号扩展的全部 128 字节、超限释放及兼容时序。该检查不能确认 NEC8 真机的链路建立或实际声音输出。

参考 [DRM 对 I²C 短回复的处理](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/display/drm_dp_helper.c#L1690-L1716)，若显示器确认了请求但返回的字节较少，驱动保留已收前缀，并在该块中缩短后续请求。每个节拍结束前发送 STOP，续读时重选段号和准确的字节偏移。空回复、超长回复、读取失败或校验和错误会从块首重试，每块共尝试三次。拔线后丢弃未完成的数据。基础块无效会终止本轮探测，单个坏扩展不影响后续块。原生 DPCD 读取仍要求回复长度完全匹配。

只接受通过校验、数据块边界和音频描述符长度合法的 CTA 第 3 版及以上扩展。找到 Basic Audio 或符合双声道、48 kHz、16 位要求的 LPCM 短描述符后停止扫描。读取失败或未找到匹配项时显示 `no PCM in EDID`。

端口 B、C、D 分别使用 5、6、7 号引脚。按显示管线检查转换器连接和格式。设置音频输出后等待帧计数变化，使用硬件自动计算的 Maud、Naud，再设置通道分配、DP 音频信息帧和流标签。对带输出放大器的引脚[解除静音](https://github.com/torvalds/linux/blob/v6.6/sound/pci/hda/patch_hdmi.c#L753-L760)，回读可选连接、流标签和引脚输出位。参考 [i915 音频使能顺序](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/display/intel_audio.c#L625-L658)、[音频寄存器](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/display/intel_audio_regs.h)、[Intel HDA 显示引脚映射](https://github.com/torvalds/linux/blob/v6.6/sound/pci/hda/patch_hdmi.c#L2551-L2636)和[双声道分配](https://github.com/torvalds/linux/blob/v6.6/sound/hda/hdmi_chmap.c#L88)。

播放时，驱动约每四分之一秒检查一次显示音频通路。确认音频功能组仍在 D0 后，先检查 Intel 节点 8 的引脚、转换器及 DP 1.2 使能位。缺失时按当前读值补回这两个控制位，保留其他位并回读，然后重新检查引脚、转换器和信息帧。设置未生效或应答丢失时按现有流程撤销数字输出并重新探测。镜像模式下保留模拟输出。

在支持的控制器上，EDID 探测失败、等待帧变化超时或显示音频配置失败时，驱动保留模拟流，清理本次数字输出，间隔一秒从基础块重新探测，每次连接共尝试三轮。检测到拔线、失锁、重训或端口和管线任一变化后，驱动放弃旧进度和重试计数，待链路稳定后重新探测。若切换器始终保持 HPD 和链路状态，且端口和管线不变，可按 F7 关闭再开启以重读 EDID。

实机测试时用带音频输出的 DP 屏幕，冷启动后低音量播放短促的左右声道测试音，确认第一段完整。检查耳机、模拟输出、屏幕扬声器或屏幕耳机口，记录拔插前后各输出和录音是否连续。另测带多块 EDID 的显示器，并在有声和无声屏幕之间切换。

板载麦克风或耳麦测试可在“运行”中输入 `reclevel mic`，线路输入用 `reclevel line`。参见[输入电平、左右增益与静音测试](NEC8-AUDIO.md#实机输入电平)。

在仓库根目录执行以下命令。测试在 4K QEMU 客机中替换显示寄存器、AUX、HDA verb、播放寄存器和测试样本的用户地址转换，检查模拟优先、模拟半途失败、纯数字探测、首帧样本、断开重连、读回失败、音频使能丢失时的重试上限和禁用录音。模型不检测物理信号。以下 macOS 命令复用已构建的引导器和桌面镜像，从镜像提取应用快照，避免测试读取并行构建中的应用。

```sh
out="$PWD/build/xdpk/audio"
t=tests/stage2-desktop
mkdir -p "$out"
export INCLUDE="$PWD/../fasm2/include"
export FASMG="$PWD/../fasm2/build/fasm2-bootstrap/fasmg-macos-x64"
export TMPDIR="$out" K64_QEMU_MONITOR_PIPE=1 PYTHONDONTWRITEBYTECODE=1
cp build/fasm2/BOOTX64.EFI "$out/"
"$FASMG" "-iInclude 'fasm2.inc'" kernel/kernel64.asm "$out/KERNEL64.BIN"
snap=$(mktemp -d "$out/fixtures.XXXXXX")
python3.12 -B - "$snap" <<'PY'
import runpy, sys
from pathlib import Path
snapshot = runpy.run_path("tests/stage2-desktop/fixture_manifest.py")["snapshot_manifest"]
snapshot(Path("build/fs-v1/disk-desktop.img"), Path(sys.argv[1]) / "apps", Path.cwd())
PY
export K64_TEST_DESKTOP_MANIFEST="$snap/apps/manifest.json"
python3.12 -B "$t/check-intel-cfl.py" --bin-dir "$out" --work-dir "$out"
python3.12 -B "$t/check-hda-pci.py" "$FASMG"
python3.12 -B "$t/check-hda-jack.py" --bin-dir "$out" --work-dir "$out"
python3.12 -B "$t/check-ac97-capture.py" --hda --bin-dir "$out" --work-dir "$out"
python3.12 -B "$t/run-app-checks.py" --bin-dir "$out" --jobs 1 playnote-hda playnote-hda-ich9
```

## 真机验收

1. 显示器通过 DP 直连，开机前接好键鼠。用 UEFI 启动系统后打开 HWPROBE。记录 CPU 在线数、Output、Desktop、像素格式、pitch 和 PCI 设备 ID。四核配置期望 4 个在线 CPU。Output 应为 3840×2160，Desktop 为逻辑分辨率，可以不同。通过显示器信息菜单核实实际刷新率。检查屏幕四角、颜色、鼠标定位和窗口拖动。
2. 检查各 xHCI 控制器。阶段 08 表示初始化完成。on 表示在线，ports、pwr、conn、OC 依次表示根端口总数、供电数、连接数和过流数。正常情况下 OC 为零。HID 中 K+ 表示键盘，M+ 表示指针。设备可以分布在不同控制器上。桌面诊断栏中 USB 的 01 位为键盘，02 位为指针，03 表示两者均存在。连接集线器时根端口连接数可能小于设备数。
3. 分别验证前后可用的 USB 2.0 和 3.0 插口。键鼠互换、同组和跨组都要测，包含冷启动、重启、进桌面后接入、单独拔插以及通过集线器接入。普通低速和全速 HID 接在 USB 3.x 插口时可以走 USB 2.0 逻辑端口。记录物理插口位置，避免仅凭枚举速率判断插口类型。
4. 测试字母、修饰键、锁定键、连续输入、双击、滚轮和拖动。按住按键或拖动时拔掉设备，确认没有卡键，重新接入后恢复。只接键盘时可用 Alt 加方向键移动指针、Alt 加 Enter 点击。
5. DP 直连显示器时打开 VMODE，记录端口、管线、链路时钟和通道数。拔插原显示器，恢复后记录锁定状态和帧计数。再检查连续桌面操作、音频播放和 USB 输入。另测不支持固件时序的屏幕，避免把原时序下的重连结果推广到新模式。
6. 对照 PCI ID 核对有线以太网、音频和存储控制器。当前验收机器未安装无线网卡，跳过 Wi-Fi 测试。识别出设备名称仅说明枚举成功。如有 NVMe SSD，在 HDD Info 用 F6 切换到 PCI Express NVMe，按 3 查看命名空间 ID、逻辑块大小、温度和介质错误。控制器健康统计由其各命名空间共享。如果枚举到下列 I219 设备，打开 Network status 核对驱动名、MAC 和 IP，插拔网线后分别核对 Link down 与载波恢复，再用 Ping 测试同网段地址。音频编解码器和物理插孔仍需按实际布线验证。

系统用 /nvme0/1/、/nvme1/1/ 等路径访问已挂载分区。每个命名空间独立编号，空光驱或 RAM 盘不占用 NVMe 盘号。先在有备份的测试盘验证读写。设备支持 4 KiB 逻辑块时，内核把分区地址换算为 512 字节扇区，并对非对齐写入执行读改写。文件系统本身仍受各格式所支持的扇区大小限制。

如需对照 Linux 的设备清单，可以在 Linux Live 系统以普通用户运行 `python3 tools/nec8-inventory.py --xrandr > nec8.json`。该工具只读，采集选定的 DMI 字段、PCI、USB、HDA 和 DRM 显示信息，省略序列号。没有 X 会话时可去掉 --xrandr。EDID 记录显示器声明的能力，当前 X 显示模式仅适用于当次 Linux 会话。

## Cannon Point 有线网卡

内核按 PCI ID 选择 I219 驱动。设备号来自 [Linux e1000e 的 Intel 设备表](https://github.com/torvalds/linux/blob/master/drivers/net/ethernet/intel/e1000e/hw.h)。同系列主机也可能采用其他网络控制器。

| PCI ID | 网卡 |
| --- | --- |
| `8086:15bb` | I219-LM (7) |
| `8086:15bc` | I219-V (7) |
| `8086:15bd` | I219-LM (6) |
| `8086:15be` | I219-V (6) |

驱动沿用 I218 的 PHY 所有权和自动协商逻辑。按 [e1000e 的 PCH 实现](https://github.com/torvalds/linux/blob/master/drivers/net/ethernet/intel/e1000e/ich8lan.c)，Cannon Point 通过 BAR0 偏移 0xe000 的寄存器，以 32 位访问板载 GbE 闪存。优先使用硬件加载的站点地址，仅在地址无效或需应用板级配置时读取闪存，检查存储区标记和校验和。驱动没有写入或擦除闪存的操作。

[网络测试](TESTING.md#cannon-point-i219)使用 QEMU e1000e 作为收发设备，模拟 PCH 专用寄存器。尚未验证 NEC 主板的实际 PHY、管理固件交接、超低功耗唤醒或网线重新接入后的稳定性。

## 已验证范围

QEMU q35 四核、OVMF、单 xHCI、USB 键鼠和 4K GOP 已在标准镜像上启动并通过 USB 键盘打开硬件报告。专项测试另覆盖双 xHCI、固件交接、模拟 D3hot 恢复、集线器、设备缺失与拔插、EDID 异常和 4K 缩放。[NVMe 专项](TESTING.md#pci-nvme)在虚拟 PCI 设备上验证了双控制器、多个命名空间、冷启动读取和健康日志。用户已确认 NEC 实机可启动，DP 画面、USB 键鼠和手动 DHCP 可用。自动 DHCP、SSD、各物理插口和 DP 出声仍需实测。
