# NEC8 板载模拟音频与 DP 数字音频

[NEC8 平台说明](NEC8.md)列出的 B360、Q370 和 i3-9100T 配置可用于确定测试范围。主机型号和 CPU 都不能确定板载 codec、功放接法或插孔数量。驱动按 PCI 功能、HDA 功能组、部件能力、连接表和固件插针配置选路。未取得 NEC 实机的 codec 转储和听录测试记录。

## 控制器启动

- 保留通用 PCI 类别 `0403` 探测，包括 `040300` 和 `040380`。仅对 `8086:a348` 和 `8086:9dc8` 额外接受 `040100`，尝试 BAR0 上的传统 HDA 接口。不加载 DSP 固件。其他 `0401` 设备不走这条路径。
- 对这两个 ID 查找 PCI 电源管理能力。若当前不在 D0，只修改 PMCSR 低字节的状态位，等待 10 ms 后核对状态和 BAR0 地址。地址丢失或变化时放弃该功能，不使用旧映射。启用内存访问和总线主控后读回确认。
- 复位、建立命令环和探测 codec 期间清除 PCI `0x48` 的 MISCBDCGE 位。沿用 Intel 的 TCSEL 和 No Snoop 配置。成功后恢复原来的门控位，失败时按掩码恢复配置并请求原来的电源状态。没有修改图形、显示时钟或 DP 链路。

设备号见 [Linux v6.6 PCI ID 表](https://github.com/torvalds/linux/blob/v6.6/include/linux/pci_ids.h#L2947-L2954)。类别含义见 [Intel DSP 驱动选择](https://github.com/torvalds/linux/blob/v6.6/sound/hda/intel-dsp-config.c#L593-L623)。CNL-H、CNL-LP 采用 [SKL 控制器路径](https://github.com/torvalds/linux/blob/v6.6/sound/pci/hda/hda_intel.c#L2297-L2300)，门控处理参考 [hda_intel_init_chip](https://github.com/torvalds/linux/blob/v6.6/sound/pci/hda/hda_intel.c#L507-L525)。32 位参考为相邻源码树 `../kolibrios/drivers/audio/intel_hda/hdaudio.asm` 的 `azx_init_pci` 和本仓库已有的字节掩码恢复逻辑。

## 外接 DP 数字引脚

### 显示管线晚于声卡就绪

显示管线掉电时，VMODE 可能还保留上一次的显示状态。此时按 F7 或 F8，请求会返回不可用，原有的自动启动请求继续等待。显式关闭依旧取消自动启动。

开机探测 HDA 时，若 `00:1f.3` 的 Cannon Point 控制器复位完成却没有报告编解码器，或只找到可用的 Intel 显示编解码器而显示尚未就绪，驱动会记录一次待重试标志。首次探测失败仍按原路径回收映射和 DMA 缓冲。只有缓存的失败为 I/O 错误、未绑定 PCM 后端、外接管线有效、训练结束且链路配置和锁定均已确认时，自动启动或手动启用才可清除这次失败并重新枚举一次。查询状态不触发重试，其他 PCI 功能、复位超时和分配失败不申请重试。

[模拟测试](../tests/stage2-desktop/intel-dp-pcm-fixture.inc)在显示未就绪时报告仅显示音频的编解码器，检查第二次调用命中失败缓存、通道未锁定时的启用请求、链路恢复后的重试次数、纯 DP 后端选择和关闭。测试使用模拟的 PCI 扫描与编解码器，不能确定 NEC8 上此前等待链路的实际原因。

### 同一速率下切换增强帧格式

即使 HPD 一直为高，固件也可能在链路速率、通道数和显示管线不变时切换增强帧格式。显示轮询和 HDA 在使用链路前比较实际 DDI 的 TP 第 18 位与接收端 LANE_COUNT_SET 的第 7 位。VBT 可以把 AUX 路由到其他编号，读取发送端状态时仍按实际 DDI 选寄存器。固件未开放 TP 且读数为零时，只保留未获训练权限的只读路径。

只有一侧改变时，音频暂停使用这条链路。若接收端仍报告所有通道锁定，连续两轮采样也不写入训练参数。两侧一致后重新核对显示平面、时钟、通道锁定和热插拔，再恢复音频连接。切换本身不授予写入权限。重新采纳的链路显示 `OK`，驱动执行训练并验证恢复的链路显示 `RESTORED`。

[显示测试](../tests/stage2-desktop/intel-cfl-rebind-fixture.inc)覆盖接收端先切换和发送端先切换两种顺序。[播放测试](../tests/stage2-desktop/intel-dp-wake-fixture.inc)在模拟输出播放期间往返切换，核对 DP 重新同步、原播放流所有权和训练写入次数。这些模拟结果不能确定 NEC8 上 `waiting for link` 的原因。

### 显示器唤醒后恢复数字播放

显示器休眠时，热插拔信号 HPD 可能一直保持连接。这时只靠拔插事件无法重启已经失败三次的音频连接。[DP 轮询](../kernel/drivers/audio/hda-dp.inc)保留前三轮之间的一秒间隔。若 EDID 仍读不完整、使能后等不到下一帧或 HDA 路由失败，桌面随后依次等待 5、10、20、30 秒，每次只发起一轮探测，此后每 30 秒一轮。等待画面恢复时若帧号已变化，可以提前发起下一轮。仍须先重新读取 EDID，再等音频使能后的新帧，才允许连接 codec。若三轮都未找到可用 PCM 且最后一轮读完全部 EDID 块，停止定时探测。F7 关闭同样停止探测。

播放中每次到期复查路由时还会比较帧号。帧计数回绕同样视为画面推进。若连续一秒未观察到变化，即使 HPD 在线且 codec 回读正常，也会释放数字路由并按上述间隔重试。桌面轮询、纯 DP 查询和写入共用这个检查，复查最小间隔为 250 毫秒。

重新连接满一秒、画面已推进且链路与音频路由复查通过后，才清除连续失败记录。短暂恢复又掉线的设备不会立即得到新一组三轮机会。即使端口和管线未变，显示驱动报告的链路时钟或协商配置改变时也会释放旧路由，按新的链路参数配置 Maud 和 Naud。

模拟镜像保留原播放流。纯 DP 连接失败时会停止 DMA，已排队的样本可能丢失。在同一条曾通过稳定性复查的链路上，等待恢复期间的查询和写入返回 `EBUSY`，不复制新样本，也不主动读 AUX。未通过稳定性复查的链路在三轮失败后的长等待期仍返回原错误，缺少 PCM 为 `ENOENT`，路由失败为 `EIO`。驱动只恢复播放能力，客户端若已退出，需重新开始播放。

`check-intel-cfl.py` 的[唤醒模型](../tests/stage2-desktop/intel-dp-wake-fixture.inc)在 HPD 保持连接时模拟 AUX 短读、EDID 扩展校验失败、音频格式失配、帧停滞和同端口链路改速，核对每轮截止时间、模拟流所有权、纯 DP 恢复后首个样本和 F7 关闭。该模型不能替代实机验证。建议在 NEC8 上保持 4K 输出并让显示器休眠超过一分钟，在不拔线的情况下唤醒，等待至多一个探测间隔再加上 EDID 和配置时间，检查持续播放与 F8 两声道。此处只处理显示链路重新可用后的音频恢复，不负责整机休眠或显示链路训练。

### 播放中检查音频部件的电源状态

原先只在连接前确认音频功能组、插针和转换器已进入 D0。播放期间，如果某个部件转入低功耗状态而其他寄存器保留原值，驱动仍会报告就绪。原本就处于 D0 的部件不会出现在电源恢复记录里，单独检查这份记录会漏掉它们。

[连接时](../kernel/drivers/audio/hda-dp.inc)分别记录插针和转换器是否支持电源控制。[开针后和每次到期复查](../kernel/drivers/audio/hda-dp-route.inc)先读功能组，再读支持电源控制的插针与转换器，共增加一至三条 `GET_POWER_STATE`。能力位和状态字段见 32 位 `../kolibrios/drivers/audio/intel_hda/CODEC_H.INC` 中的 `AC_WCAP_POWER`、`AC_PWRST_SETTING` 和 `AC_PWRST_ACTUAL`。沿用[上电路径](../kernel/drivers/audio/hda-power.inc)的判断，要求请求和实际状态均为 D0，且第 8 位错误标志为零。读取超时或状态不符时释放数字路由，按已有退避策略重新连接。正常复查不写电源寄存器，也不在样本提交时等待唤醒。

`check-intel-cfl.py` 的[路由模型](../tests/stage2-desktop/intel-dp-route-fixture.inc)注入超时、全 1、错误标志和单独的请求或实际状态变化，核对四种部件能力组合、查询顺序和模拟镜像播放连续性。[纯 DP 模型](../tests/stage2-desktop/intel-dp-pcm-fixture.inc)仅将转换器改成 D3。第 24 个节拍仍能查询播放队列，第 25 个节拍写入返回忙且未复制样本，DMA 停止。重连时只唤醒转换器，重新写入后 DMA 恢复，F7 关闭时还原重连前的 D3 请求。模型不能确认 NEC8 实机是否会发生这种状态变化，也未测量新增命令的时延。实机需在显示器休眠和唤醒前后检查 F7、F8 及连续播放。

### 音频信息帧和发送中断恢复

选择音源和设置通道数前保存的音频信息帧可能与配置后的内容不同。此前驱动会跳过快照中已匹配的字节，开针后也没有检查信息帧是否仍在发送。如果只有发送模式被关闭，显示链路和转换器正常，F7 仍会显示立体声就绪。

Linux v6.6 [检查发送模式和完整帧，并在更新时写入整帧](https://github.com/torvalds/linux/blob/v6.6/sound/pci/hda/patch_hdmi.c#L597-L628)。[索引高三位选择数据包，低五位选择包内字节](https://github.com/torvalds/linux/blob/v6.6/sound/pci/hda/patch_hdmi.c#L408-L429)。[发送方式](https://github.com/torvalds/linux/blob/v6.6/include/sound/hda_verbs.h#L395-L402)包含关闭、单次和尽力重复发送。原版 KolibriOS 的 `../kolibrios/drivers/audio/intel_hda/CODEC_H.INC` 也列出 `GET_HDMI_DIP_INDEX` 和 `GET_HDMI_DIP_XMIT` 命令。

[DP 路由](../kernel/drivers/audio/hda-dp-route.inc)在建立连接时逐字节写入并回读 14 字节音频信息帧，保留原快照供回滚。开针后和每次到期的路由复查先确认当前选中包 0，再核对发送方式 `0xc0`。若已切换到其他包，不查询该包的发送方式。确认包号后保存字节偏移，必要时将偏移调到 0，通过连续 14 次读取核对整帧。正常、失配和读取超时都尝试恢复并核对原偏移。复查期间只写索引，不改动信息帧和发送方式。帧失配、读取失败或无法恢复偏移时沿用释放、退避和重新连接流程。

在仓库根目录运行 `python3.12 -B tests/stage2-desktop/check-intel-cfl.py`。[路由模型](../tests/stage2-desktop/intel-dp-route-fixture.inc)模拟配置前整帧匹配、改变通道数时重置帧内容，并检查开针后读超时、全 1 应答、播放中单次发送、包选择变化、包内偏移保持和模拟镜像连续性。另对 14 个字节分别注入单字节错误，并检查末字节读取超时及恢复索引的应答丢失。[纯数字播放模型](../tests/stage2-desktop/intel-dp-pcm-fixture.inc)只关闭信息帧发送，第 24 个节拍查询仍可用，第 25 个节拍写入返回忙，验证尚未复制样本、DMA 已停止，退避后恢复发送并接受下一次写入。这些是故障注入结果，尚未在 NEC8 实机确认会发生此类复位或测量附加命令的时延。

### 立体声通道槽配置与失配恢复

原先驱动在选择音源和设置通道数之前保存通道槽，配置时会跳过快照中已匹配的槽。若此间映射改变，或者播放中右槽改接左声道，即使流标签、通道数和放大器都正确，F7 仍可能显示立体声就绪。

Linux v6.6 的 [hdmi_setup_audio_infoframe](https://github.com/torvalds/linux/blob/v6.6/sound/pci/hda/patch_hdmi.c#L719-L732) 在设置通道数后每次都配置映射。[标准映射函数](https://github.com/torvalds/linux/blob/v6.6/sound/hda/hdmi_chmap.c#L321-L367)按[立体声表项](https://github.com/torvalds/linux/blob/v6.6/sound/hda/hdmi_chmap.c#L86-L88)写入全部八个槽，[GET 只取高四位](https://github.com/torvalds/linux/blob/v6.6/sound/hda/hdmi_chmap.c#L173-L187)。命令号也与原版 KolibriOS 的 `../kolibrios/drivers/audio/intel_hda/CODEC_H.INC` 一致。

[DP 路由](../kernel/drivers/audio/hda-dp-route.inc)每次连接都写入并回读八个槽。槽 0、1 分别选择流通道 0、1，槽 2–7 设为禁用值 `0xf`。快照仍用于回滚。开针后和每次到期的路由检查各增加八条 `GET_HDMI_CHAN_SLOT`，正常轮询不写槽，也不移动信息帧游标。定期检查是本驱动的恢复策略。超时、全 1 或映射错误沿用下述释放和退避流程。

`check-intel-cfl.py` 的[路由模型](../tests/stage2-desktop/intel-dp-route-fixture.inc)在设置通道数时重置原已匹配的映射，另在开针后模拟右槽超时和末槽全 1，播放中逐槽注入失配并检查模拟镜像继续运行。[纯 DP 模型](../tests/stage2-desktop/intel-dp-pcm-fixture.inc)把右槽改接左声道，检查第 24 个节拍查询仍正常，第 25 个节拍的写入未复制样本、DMA 停止，退避后恢复左右映射和播放。尚未在 NEC8 上确认槽位会重置，也未测量新增命令的延迟。实机应在显示器休眠唤醒和重新插拔后用 F8 核对左右声道，并检查持续播放有无停顿。

### PCM 播放前清除残留的 IEC 编码类型

Intel `8086:280b` 使用 Linux v6.6 的 [Haswell 系列处理路径](https://github.com/torvalds/linux/blob/v6.6/sound/pci/hda/patch_hdmi.c#L4322)。[hdmi_setup_stream](https://github.com/torvalds/linux/blob/v6.6/sound/pci/hda/patch_hdmi.c#L902-L920) 在绑定流之前为高码率非 PCM 音频（HBR）设置 IEC Coding Type（ICT）为 1，其他格式清零。原先本驱动只写数字转换器控制的第一字节，若第三字节留有 HBR 设置，转换器的编码类型就与本机的 48 kHz 立体声 PCM 不符。

[DP 路由](../kernel/drivers/audio/hda-dp-route.inc)在绑定前用 `GET_DIGI_CONVERT_1`（`0xf0d`）读取位 16–19。非零时先记录原值，再用 [`SET_DIGI_CONVERT_3`（`0x73e`）](https://github.com/torvalds/linux/blob/v6.6/include/sound/hda_verbs.h#L93-L95) 清除第三字节的低四位并回读，保留[包括 KAE 在内的高四位](https://github.com/torvalds/linux/blob/v6.6/include/sound/hda_verbs.h#L363-L364)。开针后及播放中复用第一字节的回读检查 ICT，无需增加轮询命令。失配时沿用数字路由释放和退避逻辑。恢复时重新读取高四位，只还原本次改过的 ICT，即使引脚设备条目无法重选也会尝试。若读取失败则跳过该项，避免覆盖其他位。

`check-intel-cfl.py` 的[路由模型](../tests/stage2-desktop/intel-dp-route-fixture.inc)要求在绑定前把第三字节从 `0x81` 改为 `0x80`，检查已为 PCM 时免写、忽略写入、应答丢失、无效回读、恢复重试及播放中 ICT 位 3 改变。[纯数字播放模型](../tests/stage2-desktop/intel-dp-pcm-fixture.inc)单独改变 KAE 后仍能播放，再置 ICT 为 1，检查下一次到期写入没有复制样本、DMA 停止、退避后恢复播放及 F7 关闭时保留最新 KAE。模型不能证明 NEC8 启动时存在 HBR 残值。实机应对比冷启动和播放过 HBR 后热重启的转换器读数，检查 F7 状态并用 F8 试听左右声道。

### 显示链路正常时恢复丢失的音频路由

在 Coffee Lake 的 `8086:280b` 上，HPD、音频使能和 Maud/Naud 都正常时，原先的 `DP_ON` 路径无法发现引脚选源或转换器流绑定已经改变。Linux v6.6 [将该 codec 归入 Haswell 系列处理路径](https://github.com/torvalds/linux/blob/v6.6/sound/pci/hda/patch_hdmi.c#L4322)，其 [Intel 引脚修正](https://github.com/torvalds/linux/blob/v6.6/sound/pci/hda/patch_hdmi.c#L2733-L2748)先选择设备条目，再[核对选源](https://github.com/torvalds/linux/blob/v6.6/sound/pci/hda/patch_hdmi.c#L981-L994)。命令和流标签编码另见原版 KolibriOS 的 `../kolibrios/drivers/audio/intel_hda/CODEC_H.INC` 与 `CODEC.INC` 中的 `hda_codec_setup_stream`。

[驱动](../kernel/drivers/audio/hda-dp.inc)在开针后和运行中复用[路由核验](../kernel/drivers/audio/hda-dp-route.inc)。电源检查通过后，多条目引脚先确认仍选中 SST 条目 0，再核对引脚控制、信息帧、多连接选源、流标签和起始通道、格式、通道数及数字控制首字节。正常检查结束时恢复原信息帧游标。桌面轮询与纯数字播放的查询、写入共用一个检查期限。250 ms 是本驱动选取的最小间隔，期间仍逐次检查显示链路，codec 故障可能到下次检查才会发现。

超时、无效读数或失配时释放数字路由，按上述间隔重试。模拟镜像继续播放。纯数字播放停止 DMA，发现故障的写入在复制样本前返回忙或错误。释放时若设备条目变化，先重新选择并确认条目 0。若无法确认，跳过引脚、增益、通道槽和信息帧恢复，避免写错条目，继续尝试恢复转换器、原设备选择、厂商配置与电源。此时原引脚可能仍保留播放设置。

`check-intel-cfl.py` 的[路由模型](../tests/stage2-desktop/intel-dp-route-fixture.inc)检查第 24 和 25 个时钟节拍、固定连接、六处独立字段变化、格式回读超时、重选应答丢失和持续拒绝重选。[纯数字播放模型](../tests/stage2-desktop/intel-dp-pcm-fixture.inc)把运行中的 `0x30` 改为 `0x31`，检查写入被拦截、停止 DMA、退避后重新绑定并接收样本。模型不能证明 NEC8 真机会丢失这些字段。仍需在显示器休眠唤醒后核对 F7 状态，试听 F8 左右声道，并检查长时间播放是否中断。

### DisplayID 内的音频能力

部分显示器把 CTA 数据块集合放在 DisplayID 扩展内。原先只检查顶层 CTA，遇到这种 EDID 会报无可用 PCM。[DP 探测](../kernel/drivers/audio/hda-dp.inc)现在也检查 `0x70` 扩展中主版本为 1 或 2 的 DisplayID，逐个读取 `0x81` 数据块。依据见 Linux v6.6 的 [i915 自动音频选择](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/display/intel_dp.c#L2027-L2041)、[DRM 的 CTA 遍历](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/drm_edid.c#L4794-L4859)和 [DisplayID 校验](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/drm_displayid.c#L20-L66)。

每次轮询仍最多读一个 128 字节 EDID 块。外层校验通过后，另核对 DisplayID 的 4 字节头、最多 121 字节的载荷及其校验字节。嵌入的 CTA 集合没有顶层的 Basic Audio 标志，必须在同一条 LPCM 短音频描述符中声明至少两声道、48 kHz 和 16 位。即使先找到匹配项，后续块头残缺或长度越界也会使该扩展失效，驱动继续检查下一扩展。顶层 CTA 的 Basic Audio 处理保持不变。

运行 `python3.12 -B tests/stage2-desktop/check-intel-cfl.py` 可复测。[AUX 与音频模型](../tests/stage2-desktop/intel-dp-audio-fixture.inc)先用仅有 DisplayID 1.3 的接收端建立路由，拔线后换入[九个无效或不匹配的扩展](../tests/stage2-desktop/check-intel-cfl.py)，检查没有置位音频输出或绑定流。再模拟重试时首个扩展内层校验失败，第二个扩展的 DisplayID 2.0 载荷占满 121 字节，匹配项恰好止于内层校验字节之前，跨帧后应正常连接。真机仍需保存实际 EDID 并核对 F7 状态、F8 左右声道和拔插恢复。本次未增加 MST 或其他采样格式。

### 音频使能后的帧同步

[DP 轮询](../kernel/drivers/audio/hda-dp.inc)读完支持 PCM 的 EDID 扩展后，复查链路、端口和管线，置位对应管线的 `AUDIO_OUTPUT_ENABLE`。回读确认使能后，才记录当前帧号。此前用的是本轮 AUX 传输前的帧号，读 EDID 期间跨帧就可能提前结束等待。现在只有后续轮询观察到帧号变化，才清除 ELD 有效位、配置 Maud 和 Naud 并连接显示 codec。顺序参考 [i915 的 hsw_audio_codec_enable](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/display/intel_audio.c#L593-L608)。帧号一秒内未变化时沿用原有清理和重试策略。

[AUX 模型](../tests/stage2-desktop/intel-dp-audio-fixture.inc)在最后一次读取单个 CTA 扩展的 16 字节数据时推进帧号。使能后若帧号不再变化，镜像保持 SYNC，ELD 有效位、音频时钟配置和 codec 路由保持原值。[纯数字播放模型](../tests/stage2-desktop/intel-dp-pcm-fixture.inc)还检查帧号从 `0xffffffff` 回绕到 0 时能继续配置，回绕前查询和写入均返回 `EBUSY`，不复制样本或占用播放流。模型无法确认实机消隐时序和首段声音是否完整。

### 48 kHz 的 DP 音频时钟

原先所有链路都自动计算 Maud、Naud，写后只核对音频输出使能位。即便该位仍为 1，时钟设置丢失也可能让纯数字输出继续接收样本。[音频驱动](../kernel/drivers/audio/hda-dp.inc)现在按已核对的链路时钟 `cfl_clock` 选取下表的参数，满足 `链路频率 × Maud / Naud = 512 × 48000 Hz`。依据是 Linux v6.6 i915 的 [DP 参数表](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/display/intel_audio.c#L91-L142)、[配置流程](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/display/intel_audio.c#L359-L403)和[寄存器定义](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/display/intel_audio_regs.h#L53-L89)。

| 链路时钟 | Maud | Naud | AUD_CFG 写入的时钟字段 | AUD_M_CTS_ENABLE 低 22 位 |
| --- | --- | --- | --- | --- |
| 162 MHz | 512 | 3375 | `0x3000d2f0` | `0x300200` |
| 270 MHz | 512 | 5625 | `0x30105f90` | `0x300200` |
| 540 MHz | 512 | 11250 | `0x3020bf20` | `0x300200` |

跨帧后先保存该管线的两项原值，任一读到全 1 就不写。Naud 的低 12 位写到位 4–15，高 8 位写到位 20–27。其他链路时钟沿用自动模式，保留未使用的 Naud 数值。连接 codec 前后、桌面轮询和纯数字播放查询或写入时，按掩码回读。失配沿用显示音频故障的重试次数和退避。镜像保留模拟流，纯数字输出停止 DMA，等待恢复时按上节所述返回 `EBUSY` 或 `EIO`。释放时按原管线恢复时钟字段，保留无关位的最新值。显示电源或寄存器已不可访问时只能跳过相应恢复。

`check-intel-cfl.py` 的[音频模型](../tests/stage2-desktop/intel-dp-audio-fixture.inc)检查三档固定参数、324 MHz 自动模式、管线 A/C 隔离、拔线、F7 关闭和不可读的 Maud 寄存器。[路由模型](../tests/stage2-desktop/intel-dp-route-fixture.inc)在开针时改变 Naud 高位，检查配置失败后恢复原值。[纯数字播放模型](../tests/stage2-desktop/intel-dp-pcm-fixture.inc)在两次轮询之间改变 Maud，检查写入未复制样本、释放播放流以及延时重试后重新写入。模型不能证明自动模式在 NEC8 上有故障，也不能测量实际音频时钟。实机应记录链路速率，核对 F7 开关前后两项寄存器，试听 F8 左右声道和长时间播放，拔插后复测。

### 路由配置与回滚

Intel `8086:280b` 的音频功能组从低功耗状态唤醒时，原先先请求 D0，再使能全部引脚、转换器和 DP 1.2。现在参照 [Linux 的 haswell_set_power_state](https://github.com/torvalds/linux/blob/v6.6/sound/pci/hda/patch_hdmi.c#L2551-L2603)，先保存节点 8 的厂商配置并置位低两位，再请求 D0。确认 D0 后重新读取，若使能位因上电丢失，按当前值补写并核对，保留唤醒前的快照。即使功能组唤醒后应答丢失，也会先尝试恢复厂商配置，再恢复原电源请求。

SST 使用引脚的设备条目 0，与显示管线编号和连接表索引无关。原先沿用固件留下的设备选择，可能把选源和信息帧写到另一条目。现在数字引脚上电后读取 `DEVLIST_LEN` 的低 6 位。值为 0 时跳过设备选择。否则读取 `GET_DEVICE_SEL`，只接受不超过该值的索引，必要时写 `SET_DEVICE_SEL(0)` 并回读，再查询连接表。释放时先恢复信息帧和游标，再恢复原设备条目，最后还原厂商配置。依据见 [i915 的非 MST 通知](https://github.com/torvalds/linux/blob/v6.6/drivers/gpu/drm/i915/display/intel_audio.c#L783-L790)、[显示 codec 的条目映射](https://github.com/torvalds/linux/blob/v6.6/sound/pci/hda/patch_hdmi.c#L235-L251)和 [HDA 设备选择](https://codebrowser.dev/linux/linux/sound/hda/common/codec.c.html#390)。此处仅支持单流输出。

[路由快照](../kernel/drivers/audio/hda-dp-route.inc)独立于模拟播放和录音。先保存 Intel 节点 8 的原配置，开启转换器和 DP 1.2 后回读。确认连接表和 PCM 能力后，在改动输出前保存插针控制、多连接选源、流标签及起始通道、16 位流格式、通道数、数字控制第一字节、8 个通道槽和信息帧的索引、发送方式及 14 个字节。单连接不读写选源。槽号由 GET 的参数指定，只取返回的高四位。读写信息帧数据会推进游标，每次访问都重新定位并核对索引。命令见 32 位 `intel_hda/CODEC_H.INC`，另参考 [通道槽与通道数](https://github.com/torvalds/linux/blob/v6.6/sound/hda/hdmi_chmap.c#L173-L200)和[信息帧回读](https://github.com/torvalds/linux/blob/v6.6/sound/pci/hda/patch_hdmi.c#L610-L628)。

配置时先关闭原输出和信息帧发送，按 `CODEC.INC` 的 `hda_codec_setup_stream` 设置流和起始通道，写格式前延时 1 ms。已匹配的流和格式免写。每次设置都回读，开针后再检查选源和转换器。每项在发出 SET 前标记，写入生效后丢失应答也会回滚。配置失败、换链路、拔线或 F7 关闭时，先停本次尝试开启的输出和信息帧，再恢复改过的字段。流和格式都写过时先解绑，再恢复格式和原流。增益在恢复选源前还原，最后恢复原发送方式、插针控制、信息帧索引、厂商配置和电源请求。仅在恢复命令有应答且回读有效但不符时重试一次。任一步超时仍继续清理其余字段，失联或持续拒写的硬件可能保留部分新值。快照只覆盖显示 codec，显示控制器沿用已有的音频使能清理。

### DP 引脚解除静音与播放中复查

[DP 独立播放与镜像](NEC8.md#dp-独立播放与镜像)使用 Intel `8086:280b` 的外接 SST 路由。Linux v6.6 将[该 codec 归入 Haswell 系列](https://github.com/torvalds/linux/blob/v6.6/sound/pci/hda/patch_hdmi.c#L4318-L4322)，并在 [hdmi_setup_audio_infoframe](https://github.com/torvalds/linux/blob/v6.6/sound/pci/hda/patch_hdmi.c#L706-L721) 中明确指出部分 HSW+ 硬件需要每次重新设置放大器。此前驱动在回读已符合目标时省略了这次写入，开针后也只检查一次。若播放中右声道被静音，HPD、选源和流绑定都可能正常，F7 仍显示立体声就绪。

[驱动](../kernel/drivers/audio/hda-dp.inc)仅对声明输出放大器的引脚读取能力。按部件覆盖位选用引脚或音频功能组的 0 dB 档，检查它不超过最大档位。命令编码见相邻 32 位源码 `CODEC_H.INC` 的 `AC_PAR_AMP_OUT_CAP`、`AC_AMPCAP_OFFSET` 和 `AC_AMP_GET_*`。

每次建立路由时，先保存各声道原值，再写入 0 dB 并解除静音，即使初读已经匹配。单声道只操作左侧。开针后和播放中共用[路由核验](../kernel/drivers/audio/hda-dp-route.inc)，沿用 250 ms 最小间隔，正常轮询只读。读到全 1、命令超时或任一声道增益、静音位不符时，释放数字路由并按上述间隔重试。镜像失败保留模拟播放，纯数字播放停止 DMA，等待重试时返回 `EBUSY`，不消耗新样本。配置失败、拔线或 F7 关闭时，驱动在关闭数字输出后逐声道尝试恢复原值。恢复超时仍继续处理另一侧，无法保证失联的 codec 已恢复。

4K QEMU 的 [DP 音频模型](../tests/stage2-desktop/intel-dp-audio-fixture.inc)由 `check-intel-cfl.py` 运行。对只有静音开关且初值已解除静音的引脚，检查首次连接和重试各发一次双声道 `0x3b000`，正常轮询不重写。另覆盖第 24 和 25 个节拍的右侧静音、单声道增益变化、无放大器、非零 0 dB 档和命令失败回滚。[PCM 模型](../tests/stage2-desktop/intel-dp-pcm-fixture.inc)在播放中只置右侧静音位，检查查询停止 DMA、写入未复制样本、退避后恢复双声道并重新接收样本。尚未在 NEC8 上复现静音，真机需在显示器休眠唤醒和拔插后用 F8 分别试听左右声道。

[路由故障模型](../tests/stage2-desktop/intel-dp-route-fixture.inc)从设备条目 2、流及通道 `0x52`、格式 `0x4011`、已开启的插针和非零旧信息帧开始。36 组故障逐字节比对恢复结果，覆盖初读失败、设备索引越界、忽略设置、写后丢失应答、开针时掉线或 Naud 改变、恢复应答丢失、一次或连续忽略恢复。模型拒绝在错误条目上访问连接和信息帧，并检查单条目免选、固定连接、流和格式免写、模拟播放所有权及旧地址清理。电源模型要求 D0 前已经使能厂商位，并模拟上电丢失使能位及功能组唤醒应答丢失。模型在桌面定时器启动前运行，只核对写格式前的 1 ms 延时请求。实机仍须验证实际时序、厂商配置、槽映射、信息帧回读、静音与声道顺序。

## 输出与录音

32 位 `hda_generic.inc` 的 `parse_output` 优先选择 Line Out。只按这个顺序寻找一个主输出，可能让空的后置插孔取代内置扬声器。现在找到 Line Out 后还会寻找固件标为固定连接的 Speaker。每条路径都须能连到支持 48 kHz、16 位立体声的模拟 DAC。只在常规输出均不可用时尝试 Other。即使 Mic In 或 Line In 支持双向切换，也不会用作备用输出或播放中间节点。

| 插孔状态 | 播放策略 |
| --- | --- |
| 可检测的耳机已插入 | 开耳机，关主输出和独立 Line Out |
| 耳机不在，Line Out 与固定扬声器共存 | Line Out 有插头时用它，空闲时用扬声器 |
| Line Out 无可靠检测，且有固定扬声器 | 两者同时启用，检测到耳机后一起关闭 |
| 耳机无可靠检测 | 保持耳机输出，无法保证插入后自动静音 |
| 没有固定扬声器 | 保留原先的 Line Out 优先顺序，仍可使用单独的耳机或扬声器 |

### 模拟插孔检测与切换

沿用 32 位 `CODEC_H.INC` 和 `CODEC.INC` 的 `snd_hda_read_pin_sense`，只对要求触发的插针发 `SET_PIN_SENSE`。按 [Intel HDA 1.0a §7.3.3.15 和 §7.3.4.9](https://www.intel.com/content/dam/www/public/us/en/documents/product-specifications/high-definition-audio-specification.pdf#page=167)，模拟插针的位 31 表示插头是否在位。仅在支持阻抗检测时，低 31 位才表示阻抗。触发后若该字段全为 1，测量可能仍忙或无有效结果。对同时声明这两项能力的输出，`0x7fffffff` 和 `0xffffffff` 都暂缓切换。桌面每隔至少 25 ms 只复读 GET，最多三次。等待 Line Out 时仍先复查耳机。复读耗尽、命令失败或其他插针返回全 1 时，丢弃候选，保留已有输出，100 ms 后重新检测。阻抗值不用于推断插头类型。

初始化首次采样有效时立即选路。运行中按耳机、独立 Line Out、扬声器的优先级计算完整目标，两次有效采样间隔至少 25 ms 且目标相同才切换。Line Out 应答前若收到插孔事件，放弃这次判断。重复通知不能缩短确认间隔。切换先开启目标插针，再关闭其他插针，播放 DMA 保持运行。

### 耳机与后置 Line Out 独立通知

32 位 `../kolibrios/drivers/audio/intel_hda/hda_generic.inc` 的 `parse_output_jack` 会为输出插针调用 `CODEC.INC` 的 `snd_hda_enable_pin_sense`。原先 64 位驱动只订阅耳机事件，后置 Line Out 插拔需要等下一次 100 ms 轮询才能开始确认。现在固定扬声器与可检测的 Line Out 共存时，即使机器没有耳机插孔，也可由 Line Out 通知触发切换。

[通知处理](../kernel/drivers/audio/hda-rirb.inc)分别检查两个插针的通知能力，给耳机和 Line Out 分配标签 1 和 2，发送 `SET_UNSOLICITED_ENABLE` 并回读使能位和标签。单路失败仍保留另一路订阅。显示音频命令也会从同一响应环取走消息，驱动按保存的模拟 codec 地址和已订阅的标签接收事件。重复事件合并，响应环溢出后重新测量。消息本身不决定选路，桌面在下一次[插孔服务](../kernel/drivers/audio/hda-codec.inc)时按耳机优先顺序重新读取插针。

所有需要切换的检测插针都订阅成功时，每秒复查一次以恢复丢失的通知。只要还有一路缺少通知、控制器使用立即命令或响应环不足 16 项，保留 100 ms 轮询。已订阅的插针仍可提前触发检测。间隔由 24 MHz WALLCLK 计时，均为驱动策略。

### 模拟播放选源与流绑定

模拟播放通过 [路由搜索](../kernel/drivers/audio/hda-codec.inc) 和 [选源与绑定](../kernel/drivers/audio/hda-output.inc) 配置输出。驱动拒绝全 1 的 PCM 能力。部件上电后，先用 `GET_STREAM_FORMAT` 和 `GET_CONV` 读取 DAC 原格式、流标签及起始通道。两个原值都有效才允许写入。参照相邻 32 位源码 `intel_hda/CODEC.INC` 的 `hda_codec_setup_stream`，先设置标签 1、起始通道 0，写格式前等待 1 ms。绑定后回读核对流和 48 kHz、16 位双声道格式。延时失败时停止配置。

多连接选择器和插针用 `GET_CONNECT_SEL` 保存原值，写入后回读核对展开后的连接索引。固定连接和混音器不访问这个寄存器。选源、流和格式已符合目标时省去对应写入。一次探测中，共享部件沿首次成功的路径复用，避免覆盖原始快照或打断已经配置的输出。每次尝试写入之前就记录需要恢复的字段，覆盖写入生效但应答丢失的情况。HDA 驱动使用独立的 1,168 字节记录区，每次探测 codec 时重置计数，最多三条路径，每条最多 16 个部件。这样可为递归选路保留系统调用栈空间。

初读或回读超时、响应全 1 或核对不符时，不开启这条路径的插针。该模拟 codec 初始化失败后，先关闭已尝试开启的插针并恢复外置功放控制，再按相反顺序恢复选源和 DAC。流和格式都写过时，先解绑，等 1 ms 后恢复原格式，再恢复原有的非零流及起始通道。只写过一个字段就只恢复该字段。恢复命令有应答但回读确认不符时重试一次，超时或读到无效应答时继续处理其他字段和节点。纯数字回退仍使用独立标签 3。

### 模拟播放增益与静音回滚

探测时按部件的覆盖位读取本部件或功能组的放大器能力。能力全 1、0 dB 档超过最大档、读取原值超时或返回全 1 时，停止配置，不写这个放大器。对照 32 位 `intel_hda/CODEC.INC` 的 `get_volume_mute` 和 `put_volume_mute`，所选输入的展开索引放在 GET 的位 0–3 和 SET 的位 8–11，输出使用索引 0。单声道只访问左侧，立体声在写入前分别保存左右原值。

所选输入和各级输出都设到声明的 0 dB，支持静音的输出遵循系统静音状态。只写与目标不同的声道，写后回读所有有效声道的增益和静音位。核对失败时不开启该路径的插针。即使两侧都免写，也会为后续系统静音保存完整的输出控制命令。

每个部件最多占三条 8 字节记录，分别用于选源或 DAC 绑定、输出放大器及所选输入放大器。写入前记录目标声道，写后超时也参与回滚。后续插针或外置功放配置失败时，同样先尝试关闭插针、恢复 EAPD，再逆序撤销各级改动。对写过的声道逐一恢复原增益和静音位，回读确认不符时重试一次。超时或回读全 1 时继续处理另一声道和其余部件。

运行中切换系统静音时，先前只检查写命令有无应答，可能漏掉右声道仍静音的情况。现在与插孔切换共用逐声道回读，比较完整增益和静音字节。单个放大器失败时仍处理后续部件，整轮最多再试两次，间隔至少 100 ms。插孔单独静音的引脚仍保持静音。[增益模型](../tests/stage2-desktop/hda-gain-model.inc)逐项模拟 DAC 右侧忽略解除静音、增益错误、回读全 1 和超时，核对下游扬声器仍收到命令、重试时间与恢复后的左右值。

清理只能尽力恢复，通信失效、延时失败或持续忽略写入时无法保证硬件状态。

### 播放电源回滚

参照相邻 32 位源码 `intel_hda/CODEC.INC` 的 `snd_hda_set_power_state` 和 `CODEC_H.INC` 的 `AC_PWRST_SETTING`、`AC_PWRST_ACTUAL`，先读 `GET_POWER_STATE`（`0xF05`）。对音频功能组和路径上声明电源控制能力的部件，仅保存低四位的原请求，不把可能滞后的实际状态写回。超时、响应全 1、电源错误或请求值超出 D0 至 D3 时停止配置。请求已为 D0 时免写；实际状态仍未到 D0 时继续等待。保留 Conexant 功能组的 10 ms 延时。唤醒后最多采样 500 次，间隔 1 ms，要求请求和实际状态均为 D0。

原请求为 D1、D2 或 D3 时，先登记节点号和原请求，再发送 `SET_POWER_STATE`（`0x705`），写入生效后丢失应答也会回滚。模拟播放另用 100 字节，含计数、容量和最多 49 对记录（一个功能组及三条各 16 个部件的路径）。共享节点只处理一次。跳过不可用的功能组之前先恢复其电源请求，无法确认恢复则放弃该 codec。选路失败时，先撤销插针、EAPD、增益、选源和 DAC 改动，恢复原插针控制后才逆序恢复电源，功能组最后。模拟初始化成功即清空电源记录；插孔切换只操作插针和静音，失败重试不改变已配置路径的电源。

DP 使用独立的 8 字节记录，按功能组、数字插针、转换器的顺序唤醒。尚未开始绑定流就失败时也会回滚已尝试的电源写入，不向未配置的节点发送解绑命令。配置失败、换链路、拔线或 F7 关闭时，先释放已配置的数字输出并恢复放大器，再在原 DP codec 地址上逆序恢复电源，不使用模拟播放或录音的记录。

逐项回读错误位和请求位，不等待物理断电。只有恢复命令已应答、回读有效但请求不符时才重试一次；超时、无效回读或重试仍不符时继续其余记录，不把失败记录带到下一次探测。模拟初始化失败返回 `EIO`，DP 沿用已有状态和重试策略。失联或拒绝写入的部件可能仍在 D0，回读成功也不能证明实际功耗已降低。

### 模拟播放插针控制回滚

参照 32 位 `intel_hda/hda_generic.inc` 读取 `pin_ctl` 和 `parse_output` 的开针步骤，以及 `CODEC_H.INC` 的 `AC_PINCTL_*` 位定义，驱动在写入前用 `GET_PIN_WIDGET_CONTROL`（`0xF07`）保存控制字节，包括输入、偏压、输出和耳机驱动位。超时或响应全 1 时不向该插针发送 `SET_PIN_WIDGET_CONTROL`（`0x707`）。原值有效时先登记节点和原值，再尝试写入，即使写入生效后丢失应答也能回滚。

探测记录区的前 16 字节可容纳三个插针的控制值、EAPD 原值和计数。初始化失败时，先逆序尝试关闭插针并恢复 EAPD，再撤销增益、选源和 DAC 设置，最后逆序写回原有的非零插针控制值。原值为零的插针已在关闭时处理。正常开关输出只核对输出和耳机使能位，恢复原值时核对整个控制字节。仅在收到应答且回读确认不符时重试一次。超时、回读全 1 或两次写入都不生效时，继续处理其余记录。

### 模拟输出上电与外置功放

初始化时，即使插针没有插孔检测，也会先回读 `GET_PIN_WIDGET_CONTROL`，确认输出和耳机驱动使能位。只有 Pin Cap 位 16 明确声明支持 EAPD 的模拟输出才访问标准外置功放控制。先读 `GET_EAPD_BTLENABLE`（`0xF0C`），位 1 已置位就不写。否则保留平衡输出（位 0）和左右互换（位 2），用 `SET_EAPD_BTLENABLE`（`0x70C`）置位 1，随后再读并核对低三位。位定义见相邻 32 位源码 `intel_hda/CODEC_H.INC`。插拔和系统静音不反复切换 EAPD。

插针能力、控制或 EAPD 回读全 1、命令超时或核验不符会使该模拟 codec 初始化失败。若后续插针上电失败，也会按逆序尝试关闭本轮开启过的插针，并恢复本轮尝试修改的 EAPD，包括写入后丢失应答的情况。清理某一步超时仍继续其余步骤，随后可探测其他 codec 或回退到可用的 DP。EAPD 回读只能确认控制位，实际功放供电和极性仍需真机听测。

原先回滚 EAPD 只发送一次恢复命令。若设备应答却没有保存设置，模拟输出初始化失败后，功放仍可能保持开启，或丢失平衡输出、左右互换位。[恢复逻辑](../kernel/drivers/audio/hda-codec.inc)现通过[控制值回读](../kernel/drivers/audio/hda-converter.inc)核对原来的低三位，忽略保留位。只有收到有效应答且回读不符才重试一次。写入或读取超时、回读全 1、第二次仍不符时继续清理其余插针、DAC 和电源，此时不能确认该功放已经恢复。已经开启且未被驱动改动的功放不会收到恢复命令。

### 插针静音与系统静音

切换时用 `GET_PIN_WIDGET_CONTROL` 回读输出和耳机驱动使能位。插针有支持静音的输出放大器时，关闭前先将它静音，重新启用时先确认插针已开启，再按系统静音状态恢复放大器。用 `GET_AMP_GAIN_MUTE` 核对左右声道的静音位，单声道只访问左声道。无独立静音能力的插针只做插针控制和回读。插拔不改变共享 DAC 或选择器的增益，解除系统静音也会保持未选插针的放大器静音。

每次换路径在栈上独立记录本轮插针值，首次插孔检测也沿用这一逻辑。目标未能开启时不关闭旧路径。关闭阶段有一处失败时仍尝试关闭其余未选输出。读不到原值的插针只尝试局部静音。任一步失败后，逆序尝试将已写过的插针逐一静音并恢复切换前的控制字节。即使静音失败也继续恢复，局部静音标记保留到下次成功启用。此时活动掩码为零，下一次通知或 100 ms 后重新检测并尝试切换。没有独立静音能力、通信失效或硬件拒绝写入时，不能保证外放静音。

### 录音选路

每次开始录音只在请求的类型内选路。Mic In 和 Line In 都先跨 ADC 查找检测到插头的插孔，再选择固定或无可靠检测能力的输入。同一插针经不同 ADC 或选择器可达时只测量一次。只剩空插孔时，Mic In 返回 `ENOENT`，Line In 沿用固件顺序，允许先开始录音再插线。Line In 不加麦克风偏压。

检测沿用上文的 `snd_hda_read_pin_sense` 触发方式和阻抗字段判断。对同时支持触发与阻抗测量的输入，`0x7fffffff` 和 `0xffffffff` 均需等待。每次等待 1 ms 后只复读 `GET_PIN_SENSE`，不会重新触发。一次 START 中所有插针合计最多等待 10 次。用尽这项预算后仍未得到有效值，或检测和延时出错，返回 `EIO`，不启动录音 DMA。

单连接和多连接 ADC 都能直连插针，或经多级模拟选择器、混音器连接到 Mic In 或 Line In。按固件顺序深度优先搜索，每条路径最多包含 ADC 和 15 个中间部件，每级最多 16 个展开输入。参照 32 位 `CODEC.INC` 的 `snd_hda_get_connections` 解包长、短连接表和范围，按展开后的索引选源。记录各节点的最短已访深度，遇到回边继续尝试其他输入。跳过数字部件、其他 ADC、播放占用的部件和输出插针。多输入混音器必须支持逐输入静音。

找到路径后，等待支持电源控制的各级进入 D0。ADC 和选择器选源已匹配时免写。修改选源后回读核对，验证混音器其余输入各声道已静音。按能力给选中的输入、独占中间部件的输出和输入插针的放大器设置 0 dB 并逐声道核对，单声道只操作左声道。索引及声道位见 32 位 `CODEC_H.INC` 的 `AC_AMP_GET_*`、`AC_AMP_SET_*`，输入索引另参考 [Linux 通用 codec 的 activate_amp_in](https://codebrowser.dev/linux/linux/sound/hda/codecs/generic.c.html#782)。每次写入前先记录恢复命令。停止、进程退出或启动失败时，先恢复 ADC，再逆序恢复插针控制、增益、静音和选择器，最后恢复电源。逐项回读核对。仅在收到写入应答且回读有效但不符时重试一次。某次恢复失败仍尝试剩余命令，STOP 报告 `EIO`。

录音启动时，插针控制和选源的原值若读到全 1，驱动会中止，避免把无效值写回。设置插针后用 `GET_PIN_WIDGET_CONTROL` 核对输入已开、输出和耳机驱动已关，以及偏压与请求一致。例如，原值为 `0x25` 的 Line In 忽略 `0x20` 写入后，输入仍开着，但 100% 偏压未撤掉。此时不会绑定 ADC。

ADC 与模拟 DAC 共用[转换器绑定与恢复代码](../kernel/drivers/audio/hda-converter.inc)，各自保存快照。先用 `GET_STREAM_FORMAT` 和 `GET_CONV` 保存原 16 位格式、流标签和起始通道。两项均有效才允许写入。参照 32 位 `CODEC.INC` 的 `hda_codec_setup_stream`，先设标签 2 和起始通道 0，写格式前等待 1 ms。已匹配字段免写，最后回读核对流及 48 kHz、16 位双声道格式。两项都尝试改动时先解绑，恢复格式后再接回原来的非零流。命令编码见相邻 32 位源码 `intel_hda/CODEC_H.INC`。回读超时或不符时 START 返回 `EIO`，按已有记录回滚，不启动录音 DMA。

### 录音中插拔

[录音热切换](../kernel/drivers/audio/hda-input-hot.inc)在 START 时沿所有可用 ADC 的连接表，登记与请求类型相同、未被播放占用的模拟输入。同一插针只登记一次，按固件顺序选插针，优先保留当前 ADC 到它的路径。更换 ADC 后重新查找新 ADC 到已登记插针的连接。不同路径共用同一部件的连接表。只有一条可用输入或所有输入均不支持检测时不轮询。

仅由录音进程通过参数检查的 READ 推进检测。每隔至少 25 ms 检查一个插孔，按连接表顺序找第一个确认在位的插孔。全为空时优先回到固定或无检测输入，若没有则保持当前输入，允许重新插入。连续两轮选中同一新插针才切换。忙测量最多再读三次，等待 D0 最多再检查 20 次。两者都等后续 READ，不在音频中断中轮询，也不调用毫秒延时。读数出错时放弃本轮，恢复临时唤醒的插针。暂停读取也会暂停检测，STOP 或进程退出会清理尚未完成的测量。

如果固定输入或上游转换器需要多次 READ 才能唤醒，每次继续切换前会重新检测正在录音的外接插孔。插头已经接回时，驱动撤回备用路径的临时电源请求，保留原流标签、增益和 DMA 位置。测量忙时沿用同一轮重读次数，只有确认插孔仍为空才继续切换。

### 同一 ADC 切换

若当前末级可直连目标插针，优先只恢复并重设末级和插针。否则从 ADC 开始逐级比较两条路径的节点号和展开后的输入索引。找到第一处选源不同的 ADC、选择器或可逐路静音的混音器后，保留它之前的全部控制值。例如，ADC 接选择器，选择器可直连固定麦克风，也可经混音器接到外部插孔。插入时从选择器开始更新，同时确认混音器未选输入均已静音。拔出时恢复混音器，再切回固定麦克风。

切换前重新检查原路径与候选路径是否被播放占用。候选部件尚未进入 D0 时继续沿原路径录音。共用部件保持供电，原电源请求按新路径顺序保存，STOP 时逆序恢复。按新插针自己的控制字节和能力设置偏压。仅当分叉发生在 ADC 本身时保存左右声道增益和静音，按新的放大器索引写入并回读。其余情况下不写 ADC 增益。

同一 ADC 的切换和成功回滚均保持原流标签、格式、DMA 和所有者。切换失败时从发生分叉的部件起撤销新设置，重新应用原路径。若无法确认恢复，结束录音并报告 `EIO`。切换或回滚中正在填充的页会丢弃，READ 从下一完整页继续。

### 跨 ADC 切换

[转换器切换](../kernel/drivers/audio/hda-input-cross.inc)只在当前 ADC 接不到目标插针、且选中的候选路径使用另一只 ADC 时尝试。重新核对整条候选路径的播放占用，临时唤醒需要 D0 的部件。未就绪时保留原路径，后续 READ 继续检查。试探过程中拔线、停止录音或进程退出都会恢复临时电源请求。DP 正在使用命令通道或 codec 地址发生变化时暂缓检测。

旧 ADC 在 START 前已绑定非零流，或新 ADC 目前绑定非零流时保持原路径。左右声道各用原放大器的 0 dB 偏移和步长换算成四分之一分贝单位，再换算为目标寄存器值。目标不能精确表示该值、超出范围或无法保留静音时不切换。没有增益级的 ADC 只能表示未静音的 0 dB。切换后 GAIN_GET 返回新 ADC 的步数，可重新查询 GAIN_CAPS。

准备就绪才复位专用输入描述符，保留持有者、DMA 页和描述符列表。先解绑原 ADC 并回读确认，再将标签 2 和 48 kHz、16 位双声道格式设给新 ADC。格式写入仍遵守启动时的 1 ms 等待。复用原电源快照中仍用到的部件，只恢复已退出路径的电源。整个过程不复位控制器或输出描述符。

目标设置失败时先撤销目标设置，再恢复原路径、增益和静音。若无法确认恢复，结束录音并报告 `EIO`。发生切换或回滚时，READ 返回 0，丢弃积压数据及切换中 DMA 正在写的页，之后从下一完整页继续。录音可能有短暂停顿。

### 录音独占部件的电源恢复

选路时，检测 Mic In 和 Line In 前先检查播放占用情况。对声明电源控制的待检测插针，用栈上独立的一条记录临时唤醒，再按需触发测量并读插孔状态。等待测量期间保持 D0。无论有无插头或测量是否成功，都先恢复原请求。唤醒、检测或恢复失败返回 `EIO`。固定输入、无检测能力和固件禁用检测的插针无需这次临时唤醒。

描述符复位、缓冲区分配和录音流认领完成后，驱动在第一条电源命令前重新检查整条路径。若任何节点已归播放使用，包括暂时静音的输出，则停止连接。录音与模拟播放、DP 共用[电源处理代码](../kernel/drivers/audio/hda-power.inc)，使用独立的 36 字节记录区，最多保存 17 个节点。按 ADC、各级选择器或混音器、输入插针的顺序，只访问声明电源控制能力的部件。功能组由播放持有。

按相邻 32 位源码 `CODEC_H.INC` 的 `AC_PWRST_SETTING` 和 `AC_PWRST_ACTUAL`，`GET_POWER_STATE` 位 0–3 是请求状态，位 4–7 是实际状态。原请求已是 D0 时免写，若实际状态仍在转换则继续轮询。原请求为 D1 至 D3 时，在尝试唤醒前记录原请求，写入超时也会尝试回滚。电源错误、请求值超出 D0 至 D3 或不能确认进入 D0 时启动失败。

正常停止、退出和连接中途失败时，先恢复转换器和模拟控制，再逆序恢复电源请求。逐个回读请求位和错误位，某一级失败仍继续其余恢复，停止操作报告 `EIO`。实际状态可能滞后，回读成功不能证明已完成物理断电或降低了多少功耗。

### 共享 ADC 增益

多输入 ADC 的选源和增益可以使用不同索引。对 Realtek 模拟 HDA（codec 厂商号 `10ec`）和 Conexant `14f1:5045`，选源仍使用展开的连接索引，ADC 输入增益的保存、设置、回读和恢复都使用索引 0。已选麦克风在连接 1 时也能解除共享放大器的静音。其他 codec 保留逐输入索引。中间选择器和混音器仍按各自的输入操作。匹配依据是 codec ID，与 PCI 控制器型号无关。参考 Linux 的 [Realtek 初始化](https://github.com/torvalds/linux/blob/v6.6/sound/pci/hda/patch_realtek.c#L1120-L1131)、[CX5045 分支](https://codebrowser.dev/linux/linux/sound/hda/codecs/conexant.c.html#1196)和[输入放大器索引选择](https://codebrowser.dev/linux/linux/sound/hda/codecs/generic.c.html#795)。

按相邻 32 位源码 `CODEC_H.INC`，读取录音路径上各级增益和静音用 `GET_AMP_GAIN_MUTE`（命令高四位 `0xB`）。旧代码误用了 `GET_STREAM_FORMAT`（`0xA`）。读到全 1 或超时会中止启动。共享 ADC 设置后还要确认左右声道均已解除静音且达到声明的 0 dB，失败则回滚。

### 录音中查询和设置增益

32 位 `hda_generic.inc` 跳过录音，`CODEC.INC` 的 `get_volume_mute` 和 `put_volume_mute` 提供逐声道的命令编码。64 位应用用 `SYS_SYSTEM`、`RDI = SYSTEM_PCM_CAPTURE`（197），将下表的操作号放入 RSI。常量见 [capture-api.inc](../kernel/drivers/audio/capture-api.inc)，调用示例见 [录音探针](../tests/stage2-desktop/ac97-capture-probe.asm)。原有 START、READ、STOP 保持不变。

| RSI | 参数 | 成功时的 RAX |
| --- | --- | --- |
| 3 `PCM_CAPTURE_GAIN_GET` | 无 | ADC 实读左声道字节，右声道字节左移 8 位后与之合并 |
| 4 `PCM_CAPTURE_GAIN_SET` | RDX 左声道，R10 右声道，各 0 至 255 | 核对后的左右声道，格式同 GET |
| 5 `PCM_CAPTURE_GAIN_CAPS` | 无 | 位 0–6 为 0 dB 档，8–14 为最大档，16–22 为步长编码，24 为支持静音，其他位为零 |

先 START，再查询 CAPS 和 GET。每个声道的低 7 位为增益档，位 7 为静音。电平为 `(档位 − 0 dB 档) × (步长编码 + 1) / 4` dB。只修改一侧时，把 GET 返回的另一侧字节原样传回。增益来自所选 ADC 的输入放大器，能力按部件覆盖位取自 ADC 或功能组。不会联动插针增益、混音器或播放音量。

HDA 只允许当前录音任务操作，其他任务或停止后访问返回 `EPERM`。ADC 无输入放大器返回 `ENOENT`。超过最大档、请求不支持的静音或参数超出字节范围返回 `EINVAL`。AC’97 仍对这些操作返回 `EINVAL`。写入超时或回读不符时返回 `EIO` 并尝试恢复调整前的双声道值。如果恢复也无法确认，驱动关闭录音，应用需重新 START。正常停止或退出恢复启动前的原值。重开时按 0 dB 初始化。

## 实机输入电平

在桌面“运行”中输入 `reclevel mic`，在麦克风旁说话。测试线路输入时用 `reclevel line`。工具只在显式启动后访问录音设备。它采集 49,152 帧 48 kHz 双声道数据，约 1.024 秒，显示各声道的绝对峰值和达到 16 位正负满量程的样本数。它不会保存或回放录音。两个峰值均为零代表这段数据静音，无法单独证明接线和偏压是否正确。

带可调输入放大器的 HDA 设备会显示最大档位、0 dB 档、每档分贝数和当前的左右设置。测试时可用 `reclevel mic 1 0` 分别设置左右档位。参数是硬件档位，允许的上限以该设备的 `ADC range` 为准。支持静音的设备可以用 `reclevel mic mute 0` 静音左声道。测试结束时驱动恢复录音前的设置。未提供增益控制的设备仍可使用不带档位的测量命令。

[电平工具](../user/reclevel/reclevel.c) 使用 [KTCC 头文件](../user/ktcc/include/sys/ksys.h) 中的 `_ksys_capture_*` 接口。可在客机内重新编译和运行。

```text
tcc -Werror /kolibrios/develop/tcc/reclevel.c -o /level.bin
term --exec /level.bin mic
```

## 隔离验证

在仓库根目录复用已有的引导器、用户程序与桌面镜像。以下为本次 macOS 环境的命令，管道模式适用于无法绑定 Unix 监控套接字的环境。

```sh
(
set -e
export INCLUDE="$PWD/../fasm2/include"
export FASMG="$PWD/../fasm2/build/fasm2-bootstrap/fasmg-macos-x64"
export K64_QEMU_MONITOR_PIPE=1 PYTHONDONTWRITEBYTECODE=1
out="$(mktemp -d /private/tmp/k64-audio.XXXXXXXX)"
trap 'rm -r "$out"' EXIT
t=tests/stage2-desktop
export TMPDIR="$out"
export K64_TEST_DESKTOP_MANIFEST="$out/apps/manifest.json"
python3.12 -B - "$out" <<'PY'
from pathlib import Path
import sys
sys.path.insert(0, 'tests/stage2-desktop')
from fixture_manifest import snapshot_manifest
snapshot_manifest(Path('build/fs-v1/disk-desktop.img'), Path(sys.argv[1])/'apps', Path.cwd())
PY
cp build/fasm2/BOOTX64.EFI "$out/"
"$FASMG" "-iInclude 'fasm2.inc'" kernel/kernel64.asm "$out/KERNEL64.BIN"
python3.12 -B "$t/check-hda-pci.py" "$FASMG"
python3.12 -B "$t/check-hda-jack.py" --bin-dir "$out" --work-dir "$out"
python3.12 -B "$t/check-intel-cfl.py" --bin-dir "$out" --work-dir "$out"
python3.12 -B "$t/check-ac97-capture.py" --hda --bin-dir "$out" --work-dir "$out"
python3.12 -B "$t/check-ac97-capture.py" --bin-dir "$out" --work-dir "$out"
# 直接调用单项用例，避免套件入口从共享镜像另取应用快照。
python3.12 -B - "$out" <<'PY'
from pathlib import Path
import os, runpy, sys, tempfile
sys.path.insert(0, 'tests/stage2-desktop')
suite = runpy.run_path('tests/stage2-desktop/run-app-checks.py')
launcher = suite['launcher']
with tempfile.TemporaryDirectory(dir=sys.argv[1]) as tmp:
    esp = launcher['make_esp'](tmp, sys.argv[1])
    boot = launcher['esp_drive'](esp) + ',snapshot=on'
    for case in ('playnote-hda', 'playnote-hda-ich9'):
        suite['run_case'](case, 'qemu-system-x86_64', 1, boot, None, esp,
                          Path(os.environ['K64_TEST_DESKTOP_MANIFEST']))
PY
)
```

PCI 测试在 x86-64 或 Rosetta 下执行生产汇编，用配置空间模型检查匹配、D3hot、BAR、时钟门控及回滚。插孔测试在隔离内核中模拟 verb 响应。EFI 输入模型覆盖两个 ADC、外接与固定麦克风、触发测量、连接表填充和范围。另模拟多输入 ADC 经单声道选择器、立体声混音器连接到两种音源，检查纯环路、有出口的回边、共享播放节点、超深路径改走较短分支、展开索引越界、上电失败、增益写入后超时和恢复中途报错。QEMU 的 hda-duplex、hda-micro、hda-output 检查录放音接口与缺失输入，ICH6、ICH9 的 PlayNote 用例检查实际输出 WAV。QEMU 录音源为静音，不能验证真实麦克风电平。

[播放模型](../tests/stage2-desktop/hda-output-model.inc)通过上述插孔测试运行。27 个用例检查原值读取和设置后回读分别失败、写后超时、忽略写入、起始通道错误、插针与选择器的逆序恢复、已匹配字段免写、延时失败和恢复重试。模型记录延时请求和写入次序，不能测量实机延时。双 DAC 用例给节点 2 和 66 配置不同的原格式和非零流，在节点 66 设置格式、解绑和恢复格式后分别丢弃应答，核对两个 DAC、选源、插针和外置功放的最终状态。三插针用例另检查共享 DAC 和选择器仅配置和恢复一次。4K DP 的 PCM 模型检查模拟初始化到达开针步骤后失败，先关针，解除原先空闲的 DAC 绑定，再恢复插针原值 `0x25`，最后以标签 3 播放。

[播放增益模型](../tests/stage2-desktop/hda-gain-model.inc)通过同一插孔测试运行。16 组故障覆盖共享 DAC、选择器输入 1、已匹配的选择器输出、单声道扬声器和立体声耳机。模型逐声道统计写入，检查原值读取失败、能力无效、写后超时、单侧增益或静音错误、回读失败、后续 EAPD 失败以及清理中丢失应答。连续两次忽略右声道恢复的用例要求该侧保持未恢复的值，其余声道、选源和 DAC 仍须恢复。最后以系统静音状态重新探测并解除静音。

[插针回滚模型](../tests/stage2-desktop/hda-pin-rollback-model.inc)的 15 组故障按节点统计写入次数。探测用例给扬声器、耳机和 Line Out 分别预置 `0x24`、`0x25` 和 `0x45`，检查原值读取失败、开针后应答丢失、回读失败、恢复时仅偏压错误、恢复应答丢失和连续忽略两次恢复。换路径用例检查最后一个插针无法读取或写后超时、恢复失败后其余插针继续恢复、未触及的旧路径保持输出、局部静音与定时重试。

插孔模型还模拟共用同一 DAC 的单声道扬声器、立体声耳机和 Line Out。覆盖耳机仅左声道解除静音、扬声器应答但忽略关闭命令、插针回读全 1、放大器超时、失败后重试，以及系统静音期间插拔再解除静音。

[插孔稳定性用例](../tests/stage2-desktop/hda-jack-stable-model.inc)随 `check-hda-jack.py` 运行。模型推进 WALLCLK，统计触发、读取与写针次数，检查通知丢失、计时回绕、重复通知、短暂拔出、两种忙值交替、Line Out 抖动、耳机事件插在 Line Out 应答前、复读耗尽和重新触发。另在 Line Out 测量期间插入耳机，并在耳机测量期间重新探测不支持阻抗检测的插针，检查旧测量和订阅状态已清除。实机还需检查缓慢插拔或半插时是否短暂外放，并记录持续返回无效阻抗时的行为。

[双插孔通知用例](../tests/stage2-desktop/hda-line-events-model.inc)在 DP 命令的应答前插入另一 codec 的耳机标签和模拟 Line Out 的通知，让响应环跨过末项，检查命令应答、插针切换、共享 DAC 流标签和 DMA 所有者。另覆盖同时插拔、单路拒绝标签、通知丢失、仅后置插孔可检测和固件禁用检测。模型没有测量实体插孔从接触到发出通知的延迟，仍需在实机播放时检查外放切断和恢复。

[外置功放模型](../tests/stage2-desktop/hda-eapd-model.inc)检查无检测插针忽略开启、未声明 EAPD、已开启免写、平衡输出和左右互换位保留。最后一个插针有 14 组故障，包括 D0 错误、全 1 响应、一次或连续两次忽略恢复、仅恢复功放供电位、写后和回读超时。逐针核对读写次数、控制值、共享 DAC 的流标签与格式，随后重新初始化。

EFI 输入模型独立解码增益命令，比较同一路由下 CX5045 的共享增益和 CX5047 的逐输入增益。另用 Realtek `10ec:0256` 模拟跨级线路输入和麦克风，拒绝非零 ADC 放大器索引，检查右声道返回全 1、写入只对左声道生效、恢复左右不同的原值及失败后重启。模型中的 ID 不代表已确认 NEC 的实际芯片。

[录音检测用例](../tests/stage2-desktop/hda-input-detect-model.inc)模拟两个 ADC 共用一个插孔、第二个 ADC 另接一个插孔。检查 Line In 有线优先、固定输入和固件禁用检测时的回退、空载启动、重开时换线和无偏压选源。让 D3 线路输入依次返回两种忙值和有效样本，核对触发次数、等待次数和电源恢复。另测麦克风最后一次复读成功、超时、延时失败及跨插孔的等待上限。

[录音热切换用例](../tests/stage2-desktop/hda-input-hot-model.inc)调用实际 START、READ、增益和 STOP 路径，模拟 DMA 位置与硬件寄存器。检查插头抖动、WALLCLK 回绕、非持有者读取、阻抗忙值、独立及共享增益、D3 唤醒与恢复、选择器两端换线与全部空载、末级混音隔离、丢弃跨环尾的切换页、写后应答丢失、回退失败停录。同 ADC 测试中禁止重写流标签或格式。

[多级选源模型](../tests/stage2-desktop/hda-input-branch-model.inc)分别在 ADC、选择器、混音器处分叉，检查插拔时保持流、共享或独立增益和 DP 播放状态。覆盖目标被播放占用、D3 唤醒、静音隔离、切换写后超时和回滚失败。另一只 ADC 也能连接同一插孔时，仍沿当前 ADC 的选择器切换。模型在过渡页和下一页填入不同数据，调用 READ，逐字核对返回的 4096 字节，并确认输入描述符从启动后未再复位。

[跨 ADC 模型](../tests/stage2-desktop/hda-input-cross-model.inc)用 ADC 2 连接固定麦克风，ADC 3 连接外接插孔，两者的增益步长分别为 0.5 和 1 dB。检查插拔、保留录音所有权、复用 DMA 环、双声道静音和精确增益、无法换算的电平、播放占用、非零流标签、标签写后超时和回滚失败。另在 D3 唤醒期间拔线或退出录音进程。模拟 DP 和模拟音频使用相同节点号及不同 codec 地址，检查输出描述符与播放所有权不变。

[录音模型](../tests/stage2-desktop/hda-input-model.asm)还注入插针或选源原值全 1、线路输入忽略写入、麦克风丢失偏压、方向位错误和回读超时。插针核对失败时禁止写 ADC 格式和标签。另模拟 ADC 格式、标签或起始通道错误及绑定后读超时，检查恢复原标签、格式、插针、增益及两级选源，并在解除故障后重开。模型只能核对寄存器，无法测量实际偏压。

[录音电源与转换器用例](../tests/stage2-desktop/hda-input-power-model.inc)要求外接麦克风插针从 D3 唤醒后才能测量，覆盖有插头、空插孔、无效响应、唤醒或恢复应答丢失和播放占用。完整路径让 ADC、选择器、混音器、输入插针分别请求 D3、D1、D2、D3。另模拟 D0 请求尚未生效、混音器连续 500 次未就绪、选择器忽略输出增益、无效快照、延时失败、唤醒或绑定写后超时、恢复应答丢失、一次或连续两次忽略写入。休眠前检查原流和通道字节 `0x53`、格式 `0x4011` 和模拟控制。插孔模型用立即命令接口验证播放占用的路径不会收到录音电源查询，并检查独立录音路径停止后播放仍保持 D0。

[播放电源模型](../tests/stage2-desktop/hda-power-model.inc)的 17 组用例通过插孔测试运行。核对共享 DAC 和选择器只唤醒一次，未声明电源控制的插针不访问电源，原请求为 D0 时免写。注入快照异常、唤醒应答丢失、回读超时、后续 EAPD 失败、恢复应答丢失及一次或连续两次忽略恢复。逐项检查写入顺序、原插针和 DAC 是否先恢复，以及功能组回退、失败退出和插孔重试。DP 模型另在转换器唤醒和插针恢复时丢弃应答，检查早期失败、放大器配置失败、断开和关闭后的电源顺序、codec 地址与模拟播放所有权。

在线调节用例检查独立左右电平和静音、功能组能力继承、无输入放大器、超界参数和外部电平变化。模型在写入后模拟一次或连续两次超时，分别检查恢复上次电平和通知调用方关闭录音，并核对启动时的恢复记录数量不变。用户态探针通过系统调用检查录音所有权、调节后继续读取、停止和进程退出后的重开。

## 真机待验

1. 用 Linux Live 的 `python3 tools/nec8-inventory.py` 记录 PCI 和 codec 标识。另保留对应 `/proc/asound/card*/codec#*` 的 Pin Default、Pin Cap、EAPD、连接列表和功放能力，清单只含 codec 摘要。分清模拟 codec 与显示音频功能。
2. 分别冷启动和重启。低音量持续播放，检查空插孔、开机前插入、运行中插拔、耳机与 Line Out 同时接入及逐个拔出。再在系统静音时插入耳机，解除静音后检查耳机左右声道和扬声器漏音，拔出后检查外放恢复。
3. 对每个实际存在的 Mic In 和 Line In 单独录音，检查左右声道、电平、串音、停止后重开以及边播边录。记录 CAPS 和初始 GET，使用稳定音源分别调低左右声道，核对回读、录音幅度和重开后的 0 dB。支持静音时单独验证每侧静音和恢复。组合耳麦口还需核对麦克风节点和偏压。另在插针休眠后分别带插头和空载启动录音，比较检测前后、STOP 和进程退出后的电源请求、ADC 格式、标签及通道，确认播放节点持续工作。
4. 若同一 ADC 存在多个同类型输入，按实际连接表分别验证末级直连和经过多级选择器或混音器的路径。持续录音时依次插入、拔出和换线，监听切换前后的音源，测量恢复时间和缺失帧数。检查增益和静音是否保留，录音中是否有爆音、偏压异常或其他输入串入，拔线后固定麦克风能否重新拾音。
5. 若固定与外接麦克风分属不同 ADC，在 DP 持续播放期间分别插拔。记录两只转换器切换前后的标签、增益、录音缺口和恢复时间，检查 DP 声音是否持续正常，以及退出录音后两条路径的电源请求是否恢复。

尚未验证 Cannon Point 实际复位时序、固件交接、D3hot 恢复及 NEC 板级布线。其他共享 ADC 型号仍需依据 codec 转储核对。未处理需要 DSP 的数字麦克风、SSP、SoundWire、厂商私有系数或 GPIO 控制的功放、专用耳麦识别。DP 音频不在本模拟录音测试范围内。
