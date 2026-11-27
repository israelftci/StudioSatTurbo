// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com

#include "StudioSatTurbo.h"

#include "clap/clap.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace alientos {

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr const char* kPluginId = "com.alientostudio.studiosatturbo";

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr const char* kPluginName = "Studio Sat Turbo";

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr const char* kPluginVendor = "Aliento Studio";

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr const char* kPluginVersion = "1.1.2";

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr const char* kPluginDescription =
    "Warm and cold saturation with pre high pass and low pass for mastering.";

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr uint32_t kStateMagic = 0x53535454u;

// Creado por Israel Torres
// El día 27/11/2026 09:15
// alientostd@gmail.com
// Modificado por Israel Torres
// El día 27/11/2026 11:22
// alientostd@gmail.com
static constexpr double kOutputGainStep = 1.0;

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
struct ParamDescription
{
    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    clap_id id;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    const char* name;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double minValue;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double maxValue;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double defaultValue;
};

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr ParamDescription kParamDescriptions[StudioSatTurboDSP::kParamCount] = {
    {StudioSatTurboDSP::kWarm, "Warm", 0.0, 100.0, 0.0},
    {StudioSatTurboDSP::kCold, "Cold", 0.0, 100.0, 0.0},
    {StudioSatTurboDSP::kHighPass, "High Pass", 0.0, 100.0, 0.0},
    {StudioSatTurboDSP::kLowPass, "Low Pass", 0.0, 100.0, 0.0},
    {StudioSatTurboDSP::kOutputGain, "Output (dB)", -6.0, 6.0, 0.0}};

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static const char* const kPluginFeatures[] = {CLAP_PLUGIN_FEATURE_AUDIO_EFFECT,
                                              CLAP_PLUGIN_FEATURE_STEREO,
                                              CLAP_PLUGIN_FEATURE_DISTORTION, nullptr};

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static const clap_plugin_descriptor_t kPluginDescriptor = {CLAP_VERSION_INIT,
                                                           kPluginId,
                                                           kPluginName,
                                                           kPluginVendor,
                                                           "",
                                                           "",
                                                           "",
                                                           kPluginVersion,
                                                           kPluginDescription,
                                                           kPluginFeatures};

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
struct StateBlob
{
    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    uint32_t magic;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    uint32_t version;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double params[StudioSatTurboDSP::kParamCount];
};

// Creado por Israel Torres
// El día 27/11/2026 09:09
// alientostd@gmail.com
static bool writeBytes(const clap_ostream_t* stream, const void* data, int64_t size)
{
    const char* bytes = static_cast<const char*>(data);
    int64_t total = 0;
    while (total < size)
    {
        const int64_t written =
            stream->write(stream, bytes + total, static_cast<uint64_t>(size - total));
        if (written <= 0)
            return false;
        total += written;
    }
    return true;
}

// Creado por Israel Torres
// El día 27/11/2026 09:09
// alientostd@gmail.com
static bool readBytes(const clap_istream_t* stream, void* data, int64_t size)
{
    char* bytes = static_cast<char*>(data);
    int64_t total = 0;
    while (total < size)
    {
        const int64_t obtained =
            stream->read(stream, bytes + total, static_cast<uint64_t>(size - total));
        if (obtained <= 0)
            return false;
        total += obtained;
    }
    return true;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
class StudioSatTurboCLAP
{
public:
    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    explicit StudioSatTurboCLAP(const clap_host_t* host);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    ~StudioSatTurboCLAP();

    StudioSatTurboCLAP(const StudioSatTurboCLAP&) = delete;
    StudioSatTurboCLAP& operator=(const StudioSatTurboCLAP&) = delete;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    const clap_plugin_t* clapPlugin() const { return &plugin_; }

private:
    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    static StudioSatTurboCLAP* self(const clap_plugin_t* plugin)
    {
        return static_cast<StudioSatTurboCLAP*>(plugin->plugin_data);
    }

    static bool CLAP_ABI pluginInit(const clap_plugin_t* plugin);
    static void CLAP_ABI pluginDestroy(const clap_plugin_t* plugin);
    static bool CLAP_ABI pluginActivate(const clap_plugin_t* plugin, double sampleRate,
                                        uint32_t minFrames, uint32_t maxFrames);
    static void CLAP_ABI pluginDeactivate(const clap_plugin_t* plugin);
    static bool CLAP_ABI pluginStartProcessing(const clap_plugin_t* plugin);
    static void CLAP_ABI pluginStopProcessing(const clap_plugin_t* plugin);
    static void CLAP_ABI pluginReset(const clap_plugin_t* plugin);
    static clap_process_status CLAP_ABI pluginProcess(const clap_plugin_t* plugin,
                                                      const clap_process_t* process);
    static const void* CLAP_ABI pluginGetExtension(const clap_plugin_t* plugin, const char* id);
    static void CLAP_ABI pluginOnMainThread(const clap_plugin_t* plugin);

public:
    static uint32_t CLAP_ABI paramsCount(const clap_plugin_t* plugin);
    static bool CLAP_ABI paramsGetInfo(const clap_plugin_t* plugin, uint32_t index,
                                       clap_param_info_t* info);
    static bool CLAP_ABI paramsGetValue(const clap_plugin_t* plugin, clap_id id, double* value);
    static bool CLAP_ABI paramsValueToText(const clap_plugin_t* plugin, clap_id id, double value,
                                           char* buffer, uint32_t capacity);
    static bool CLAP_ABI paramsTextToValue(const clap_plugin_t* plugin, clap_id id,
                                           const char* text, double* value);
    static void CLAP_ABI paramsFlush(const clap_plugin_t* plugin, const clap_input_events_t* in,
                                     const clap_output_events_t* out);

    static uint32_t CLAP_ABI audioPortsCount(const clap_plugin_t* plugin, bool isInput);
    static bool CLAP_ABI audioPortsGet(const clap_plugin_t* plugin, uint32_t index, bool isInput,
                                       clap_audio_port_info_t* info);

    static uint32_t CLAP_ABI tailGet(const clap_plugin_t* plugin);

    static uint32_t CLAP_ABI latencyGet(const clap_plugin_t* plugin);

    static bool CLAP_ABI stateSave(const clap_plugin_t* plugin, const clap_ostream_t* stream);
    static bool CLAP_ABI stateLoad(const clap_plugin_t* plugin, const clap_istream_t* stream);

private:
    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    bool init();
    bool activate(double sampleRate);
    void deactivate();
    bool startProcessing();
    void stopProcessing();
    void reset();
    clap_process_status process(const clap_process_t* processData);
    const void* getExtension(const char* id);
    void onMainThread();
    void requestParamRescan();
    void applyEvents(const clap_input_events_t* events);
    void setParamValue(int index, double value);
    double paramValue(int index) const;
    void syncDSP();

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    clap_plugin_t plugin_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    const clap_host_t* host_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    StudioSatTurboDSP dsp_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double params_[StudioSatTurboDSP::kParamCount];
};

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static const clap_plugin_params_t kParamsExtension = {
    StudioSatTurboCLAP::paramsCount,       StudioSatTurboCLAP::paramsGetInfo,
    StudioSatTurboCLAP::paramsGetValue,    StudioSatTurboCLAP::paramsValueToText,
    StudioSatTurboCLAP::paramsTextToValue, StudioSatTurboCLAP::paramsFlush};

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static const clap_plugin_audio_ports_t kAudioPortsExtension = {
    StudioSatTurboCLAP::audioPortsCount, StudioSatTurboCLAP::audioPortsGet};

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static const clap_plugin_tail_t kTailExtension = {StudioSatTurboCLAP::tailGet};

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static const clap_plugin_latency_t kLatencyExtension = {StudioSatTurboCLAP::latencyGet};

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static const clap_plugin_state_t kStateExtension = {StudioSatTurboCLAP::stateSave,
                                                    StudioSatTurboCLAP::stateLoad};

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
StudioSatTurboCLAP::StudioSatTurboCLAP(const clap_host_t* host)
    : host_(host)
{
    plugin_.desc = &kPluginDescriptor;
    plugin_.plugin_data = this;
    plugin_.init = &StudioSatTurboCLAP::pluginInit;
    plugin_.destroy = &StudioSatTurboCLAP::pluginDestroy;
    plugin_.activate = &StudioSatTurboCLAP::pluginActivate;
    plugin_.deactivate = &StudioSatTurboCLAP::pluginDeactivate;
    plugin_.start_processing = &StudioSatTurboCLAP::pluginStartProcessing;
    plugin_.stop_processing = &StudioSatTurboCLAP::pluginStopProcessing;
    plugin_.reset = &StudioSatTurboCLAP::pluginReset;
    plugin_.process = &StudioSatTurboCLAP::pluginProcess;
    plugin_.get_extension = &StudioSatTurboCLAP::pluginGetExtension;
    plugin_.on_main_thread = &StudioSatTurboCLAP::pluginOnMainThread;

    for (int i = 0; i < StudioSatTurboDSP::kParamCount; ++i)
        params_[i] = kParamDescriptions[i].defaultValue;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
StudioSatTurboCLAP::~StudioSatTurboCLAP()
{
    dsp_.release();
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
bool CLAP_ABI StudioSatTurboCLAP::pluginInit(const clap_plugin_t* plugin)
{
    return self(plugin)->init();
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void CLAP_ABI StudioSatTurboCLAP::pluginDestroy(const clap_plugin_t* plugin)
{
    delete self(plugin);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
bool CLAP_ABI StudioSatTurboCLAP::pluginActivate(const clap_plugin_t* plugin, double sampleRate,
                                                 uint32_t, uint32_t)
{
    return self(plugin)->activate(sampleRate);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void CLAP_ABI StudioSatTurboCLAP::pluginDeactivate(const clap_plugin_t* plugin)
{
    self(plugin)->deactivate();
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
bool CLAP_ABI StudioSatTurboCLAP::pluginStartProcessing(const clap_plugin_t* plugin)
{
    return self(plugin)->startProcessing();
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void CLAP_ABI StudioSatTurboCLAP::pluginStopProcessing(const clap_plugin_t* plugin)
{
    self(plugin)->stopProcessing();
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void CLAP_ABI StudioSatTurboCLAP::pluginReset(const clap_plugin_t* plugin)
{
    self(plugin)->reset();
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
clap_process_status CLAP_ABI StudioSatTurboCLAP::pluginProcess(const clap_plugin_t* plugin,
                                                               const clap_process_t* process)
{
    return self(plugin)->process(process);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
const void* CLAP_ABI StudioSatTurboCLAP::pluginGetExtension(const clap_plugin_t* plugin,
                                                            const char* id)
{
    return self(plugin)->getExtension(id);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void CLAP_ABI StudioSatTurboCLAP::pluginOnMainThread(const clap_plugin_t* plugin)
{
    self(plugin)->onMainThread();
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
bool StudioSatTurboCLAP::init()
{
    return true;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
bool StudioSatTurboCLAP::activate(double sampleRate)
{
    for (int i = 0; i < StudioSatTurboDSP::kParamCount; ++i)
        dsp_.setParam(i, params_[i]);

    return dsp_.prepare(sampleRate);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboCLAP::deactivate()
{
    dsp_.release();
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
bool StudioSatTurboCLAP::startProcessing()
{
    return true;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboCLAP::stopProcessing()
{
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboCLAP::reset()
{
    dsp_.reset();
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
clap_process_status StudioSatTurboCLAP::process(const clap_process_t* processData)
{
    if (processData == nullptr)
        return CLAP_PROCESS_ERROR;

    if (processData->in_events != nullptr)
        applyEvents(processData->in_events);

    syncDSP();

    const uint32_t frames = processData->frames_count;
    if (frames == 0)
        return CLAP_PROCESS_CONTINUE;
    if (frames > 0x7FFFFFFFu)
        return CLAP_PROCESS_ERROR;

    const int sampleCount = static_cast<int>(frames);
    const clap_audio_buffer_t* input =
        (processData->audio_inputs != nullptr && processData->audio_inputs_count > 0)
            ? &processData->audio_inputs[0]
            : nullptr;
    clap_audio_buffer_t* output =
        (processData->audio_outputs != nullptr && processData->audio_outputs_count > 0)
            ? &processData->audio_outputs[0]
            : nullptr;

    if (output != nullptr)
        output->constant_mask = 0;

    const bool hasInput32 = (input != nullptr && input->data32 != nullptr);
    const bool hasInput64 = (input != nullptr && input->data64 != nullptr);
    const bool hasOutput32 = (output != nullptr && output->data32 != nullptr);
    const bool hasOutput64 = (output != nullptr && output->data64 != nullptr);

    const float* inputLeft32 = (hasInput32 && input->channel_count > 0) ? input->data32[0] : nullptr;
    const float* inputRight32 =
        (hasInput32 && input->channel_count > 1) ? input->data32[1] : inputLeft32;
    const double* inputLeft64 =
        (hasInput64 && input->channel_count > 0) ? input->data64[0] : nullptr;
    const double* inputRight64 =
        (hasInput64 && input->channel_count > 1) ? input->data64[1] : inputLeft64;

    float* outputLeft32 = (hasOutput32 && output->channel_count > 0) ? output->data32[0] : nullptr;
    float* outputRight32 = (hasOutput32 && output->channel_count > 1) ? output->data32[1] : nullptr;
    double* outputLeft64 =
        (hasOutput64 && output->channel_count > 0) ? output->data64[0] : nullptr;
    double* outputRight64 =
        (hasOutput64 && output->channel_count > 1) ? output->data64[1] : nullptr;

    if (hasInput32 && hasOutput32)
        dsp_.process(inputLeft32, inputRight32, outputLeft32, outputRight32, sampleCount);
    else if (hasInput64 && hasOutput64)
        dsp_.process64(inputLeft64, inputRight64, outputLeft64, outputRight64, sampleCount);
    else if (hasInput32)
        dsp_.process(inputLeft32, inputRight32, nullptr, nullptr, sampleCount);
    else if (hasInput64)
        dsp_.process64(inputLeft64, inputRight64, nullptr, nullptr, sampleCount);
    else if (hasOutput32)
        dsp_.process(nullptr, nullptr, outputLeft32, outputRight32, sampleCount);
    else if (hasOutput64)
        dsp_.process64(nullptr, nullptr, outputLeft64, outputRight64, sampleCount);
    else
        dsp_.process(nullptr, nullptr, nullptr, nullptr, sampleCount);

    return CLAP_PROCESS_CONTINUE;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
const void* StudioSatTurboCLAP::getExtension(const char* id)
{
    if (id == nullptr)
        return nullptr;

    if (std::strcmp(id, CLAP_EXT_PARAMS) == 0)
        return &kParamsExtension;
    if (std::strcmp(id, CLAP_EXT_AUDIO_PORTS) == 0)
        return &kAudioPortsExtension;
    if (std::strcmp(id, CLAP_EXT_TAIL) == 0)
        return &kTailExtension;
    if (std::strcmp(id, CLAP_EXT_LATENCY) == 0)
        return &kLatencyExtension;
    if (std::strcmp(id, CLAP_EXT_STATE) == 0)
        return &kStateExtension;

    return nullptr;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboCLAP::onMainThread()
{
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboCLAP::requestParamRescan()
{
    if (host_ == nullptr || host_->get_extension == nullptr)
        return;

    const auto* hostParams =
        static_cast<const clap_host_params_t*>(host_->get_extension(host_, CLAP_EXT_PARAMS));
    if (hostParams != nullptr && hostParams->rescan != nullptr)
        hostParams->rescan(host_, CLAP_PARAM_RESCAN_VALUES);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboCLAP::applyEvents(const clap_input_events_t* events)
{
    if (events == nullptr || events->size == nullptr || events->get == nullptr)
        return;

    const uint32_t count = events->size(events);
    for (uint32_t i = 0; i < count; ++i)
    {
        const clap_event_header_t* header = events->get(events, i);
        if (header == nullptr)
            continue;
        if (header->space_id != CLAP_CORE_EVENT_SPACE_ID)
            continue;
        if (header->type != CLAP_EVENT_PARAM_VALUE)
            continue;

        const clap_event_param_value_t* event =
            reinterpret_cast<const clap_event_param_value_t*>(header);
        setParamValue(static_cast<int>(event->param_id), event->value);
    }
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboCLAP::setParamValue(int index, double value)
{
    if (index < 0 || index >= StudioSatTurboDSP::kParamCount)
        return;

    if (!(value == value))
        return;

    const ParamDescription& description = kParamDescriptions[index];
    if (value < description.minValue)
        value = description.minValue;
    else if (value > description.maxValue)
        value = description.maxValue;

    // Modificado por Israel Torres
    // El día 27/11/2026 09:15
    // alientostd@gmail.com
    if (index == StudioSatTurboDSP::kOutputGain)
        params_[index] = std::floor(value / kOutputGainStep + 0.5) * kOutputGainStep;
    else
        params_[index] = std::floor(value + 0.5);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
double StudioSatTurboCLAP::paramValue(int index) const
{
    if (index < 0 || index >= StudioSatTurboDSP::kParamCount)
        return 0.0;
    return params_[index];
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboCLAP::syncDSP()
{
    for (int i = 0; i < StudioSatTurboDSP::kParamCount; ++i)
        dsp_.setParam(i, params_[i]);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
uint32_t CLAP_ABI StudioSatTurboCLAP::paramsCount(const clap_plugin_t*)
{
    return StudioSatTurboDSP::kParamCount;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
bool CLAP_ABI StudioSatTurboCLAP::paramsGetInfo(const clap_plugin_t*, uint32_t index,
                                                clap_param_info_t* info)
{
    if (info == nullptr || index >= StudioSatTurboDSP::kParamCount)
        return false;

    const ParamDescription& description = kParamDescriptions[index];
    std::memset(info, 0, sizeof(*info));
    info->id = description.id;
    info->flags = CLAP_PARAM_IS_AUTOMATABLE | CLAP_PARAM_IS_STEPPED;
    std::snprintf(info->name, sizeof(info->name), "%s", description.name);
    info->min_value = description.minValue;
    info->max_value = description.maxValue;
    info->default_value = description.defaultValue;
    info->cookie = nullptr;
    return true;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
bool CLAP_ABI StudioSatTurboCLAP::paramsGetValue(const clap_plugin_t* plugin, clap_id id,
                                                 double* value)
{
    if (value == nullptr || id >= StudioSatTurboDSP::kParamCount)
        return false;

    *value = self(plugin)->paramValue(static_cast<int>(id));
    return true;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
bool CLAP_ABI StudioSatTurboCLAP::paramsValueToText(const clap_plugin_t*, clap_id id, double value,
                                                    char* buffer, uint32_t capacity)
{
    if (buffer == nullptr || capacity == 0 || id >= StudioSatTurboDSP::kParamCount)
        return false;

    const ParamDescription& description = kParamDescriptions[id];
    if (value < description.minValue)
        value = description.minValue;
    else if (value > description.maxValue)
        value = description.maxValue;

    const double plain = std::floor(value + 0.5);

    if (id == StudioSatTurboDSP::kOutputGain)
    {
        // Modificado por Israel Torres
        // El día 27/11/2026 09:09
        // alientostd@gmail.com
        // Modificado por Israel Torres
        // El día 27/11/2026 11:22
        // alientostd@gmail.com
        if (plain > 0.0)
            std::snprintf(buffer, capacity, "+%.0f dB", plain);
        else
            std::snprintf(buffer, capacity, "%.0f dB", plain);
        return true;
    }

    if (id == StudioSatTurboDSP::kHighPass)
    {
        if (plain <= 0.0)
            std::snprintf(buffer, capacity, "Off");
        else
            std::snprintf(buffer, capacity, "%.0f (%.0f Hz)", plain,
                          StudioSatTurboDSP::highPassFrequency(plain));
        return true;
    }

    if (id == StudioSatTurboDSP::kLowPass)
    {
        if (plain <= 0.0)
            std::snprintf(buffer, capacity, "Off");
        else
            std::snprintf(buffer, capacity, "%.0f (%.0f Hz)", plain,
                          StudioSatTurboDSP::lowPassFrequency(plain));
        return true;
    }

    std::snprintf(buffer, capacity, "%.0f %%", plain);
    return true;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
bool CLAP_ABI StudioSatTurboCLAP::paramsTextToValue(const clap_plugin_t*, clap_id id,
                                                    const char* text, double* value)
{
    if (text == nullptr || value == nullptr || id >= StudioSatTurboDSP::kParamCount)
        return false;

    if (std::strcmp(text, "Off") == 0 || std::strcmp(text, "off") == 0)
    {
        *value = 0.0;
        return true;
    }

    char* end = nullptr;
    const double parsed = std::strtod(text, &end);
    if (end == text)
        return false;

    const ParamDescription& description = kParamDescriptions[id];
    // Modificado por Israel Torres
    // El día 27/11/2026 09:15
    // alientostd@gmail.com
    double result;
    if (id == StudioSatTurboDSP::kOutputGain)
        result = std::floor(parsed / kOutputGainStep + 0.5) * kOutputGainStep;
    else
        result = std::floor(parsed + 0.5);
    if (result < description.minValue)
        result = description.minValue;
    else if (result > description.maxValue)
        result = description.maxValue;

    *value = result;
    return true;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void CLAP_ABI StudioSatTurboCLAP::paramsFlush(const clap_plugin_t* plugin,
                                              const clap_input_events_t* in,
                                              const clap_output_events_t*)
{
    StudioSatTurboCLAP* object = self(plugin);
    object->applyEvents(in);
    object->syncDSP();
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
uint32_t CLAP_ABI StudioSatTurboCLAP::audioPortsCount(const clap_plugin_t*, bool)
{
    return 1u;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
bool CLAP_ABI StudioSatTurboCLAP::audioPortsGet(const clap_plugin_t*, uint32_t index, bool isInput,
                                                clap_audio_port_info_t* info)
{
    if (info == nullptr || index != 0)
        return false;

    std::memset(info, 0, sizeof(*info));
    info->id = isInput ? 0 : 1;
    std::snprintf(info->name, sizeof(info->name), "%s", isInput ? "Input" : "Output");
    info->flags = CLAP_AUDIO_PORT_IS_MAIN;
    info->channel_count = 2;
    info->port_type = CLAP_PORT_STEREO;
    info->in_place_pair = CLAP_INVALID_ID;
    return true;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
uint32_t CLAP_ABI StudioSatTurboCLAP::tailGet(const clap_plugin_t*)
{
    return 32u;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
uint32_t CLAP_ABI StudioSatTurboCLAP::latencyGet(const clap_plugin_t* plugin)
{
    return static_cast<uint32_t>(self(plugin)->dsp_.latencyFrames());
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
bool CLAP_ABI StudioSatTurboCLAP::stateSave(const clap_plugin_t* plugin,
                                            const clap_ostream_t* stream)
{
    if (stream == nullptr || stream->write == nullptr)
        return false;

    const StudioSatTurboCLAP* object = self(plugin);
    StateBlob blob = {};
    blob.magic = kStateMagic;
    // Modificado por Israel Torres
    // El día 27/11/2026 09:09
    // alientostd@gmail.com
    blob.version = 2;
    for (int i = 0; i < StudioSatTurboDSP::kParamCount; ++i)
        blob.params[i] = object->paramValue(i);

    return writeBytes(stream, &blob, static_cast<int64_t>(sizeof(blob)));
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
bool CLAP_ABI StudioSatTurboCLAP::stateLoad(const clap_plugin_t* plugin,
                                            const clap_istream_t* stream)
{
    if (stream == nullptr || stream->read == nullptr)
        return false;

    uint32_t magic = 0;
    uint32_t version = 0;
    if (!readBytes(stream, &magic, static_cast<int64_t>(sizeof(magic))))
        return false;
    if (!readBytes(stream, &version, static_cast<int64_t>(sizeof(version))))
        return false;

    // Modificado por Israel Torres
    // El día 27/11/2026 09:09
    // alientostd@gmail.com
    if (magic != kStateMagic || (version != 1 && version != 2))
        return false;

    const int count = (version == 1) ? 4 : StudioSatTurboDSP::kParamCount;
    double values[StudioSatTurboDSP::kParamCount] = {};
    if (!readBytes(stream, values, static_cast<int64_t>(sizeof(double)) * count))
        return false;

    StudioSatTurboCLAP* object = self(plugin);
    for (int i = 0; i < count; ++i)
        object->setParamValue(i, values[i]);

    if (version == 1)
        object->setParamValue(StudioSatTurboDSP::kOutputGain, 0.0);

    object->syncDSP();
    object->requestParamRescan();
    return true;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static uint32_t CLAP_ABI factoryGetPluginCount(const clap_plugin_factory_t*)
{
    return 1;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static const clap_plugin_descriptor_t* CLAP_ABI factoryGetPluginDescriptor(
    const clap_plugin_factory_t*, uint32_t index)
{
    return (index == 0) ? &kPluginDescriptor : nullptr;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static const clap_plugin_t* CLAP_ABI factoryCreatePlugin(const clap_plugin_factory_t*,
                                                         const clap_host_t* host,
                                                         const char* pluginId)
{
    if (pluginId == nullptr || std::strcmp(pluginId, kPluginId) != 0)
        return nullptr;

    StudioSatTurboCLAP* plugin = new StudioSatTurboCLAP(host);
    return plugin->clapPlugin();
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static const clap_plugin_factory_t kPluginFactory = {factoryGetPluginCount,
                                                     factoryGetPluginDescriptor,
                                                     factoryCreatePlugin};

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static bool CLAP_ABI entryInit(const char*)
{
    return true;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static void CLAP_ABI entryDeinit()
{
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static const void* CLAP_ABI entryGetFactory(const char* factoryId)
{
    if (factoryId == nullptr)
        return nullptr;
    if (std::strcmp(factoryId, CLAP_PLUGIN_FACTORY_ID) != 0)
        return nullptr;
    return &kPluginFactory;
}

} // namespace alientos

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
extern "C" CLAP_EXPORT const clap_plugin_entry_t clap_entry = {CLAP_VERSION_INIT,
                                                               alientos::entryInit,
                                                               alientos::entryDeinit,
                                                               alientos::entryGetFactory};
