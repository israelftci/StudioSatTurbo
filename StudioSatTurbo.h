// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com

#pragma once

namespace alientos {

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
class StudioSatTurboDSP
{
public:
    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    // Modificado por Israel Torres
    // El día 27/11/2026 09:09
    // alientostd@gmail.com
    enum ParamId
    {
        kWarm = 0,
        kCold = 1,
        kHighPass = 2,
        kLowPass = 3,
        kOutputGain = 4,
        kParamCount = 5
    };

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    StudioSatTurboDSP();

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    ~StudioSatTurboDSP();

    StudioSatTurboDSP(const StudioSatTurboDSP&) = delete;
    StudioSatTurboDSP& operator=(const StudioSatTurboDSP&) = delete;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    bool prepare(double sampleRate);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    void release();

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    void reset();

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    void setParam(int index, double value);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double param(int index) const;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    bool isPrepared() const;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double sampleRate() const;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    int tailFrames() const;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    int latencyFrames() const;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    static double highPassFrequency(double slider);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    static double lowPassFrequency(double slider);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    void process(const float* inL, const float* inR, float* outL, float* outR, int frames);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    void process64(const double* inL, const double* inR, double* outL, double* outR, int frames);

private:
    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    struct Biquad
    {
        // Creado por Israel Torres
        // El día 27/11/2026 08:56
        // alientostd@gmail.com
        double b0;

        // Creado por Israel Torres
        // El día 27/11/2026 08:56
        // alientostd@gmail.com
        double b1;

        // Creado por Israel Torres
        // El día 27/11/2026 08:56
        // alientostd@gmail.com
        double b2;

        // Creado por Israel Torres
        // El día 27/11/2026 08:56
        // alientostd@gmail.com
        double a1;

        // Creado por Israel Torres
        // El día 27/11/2026 08:56
        // alientostd@gmail.com
        double a2;

        // Creado por Israel Torres
        // El día 27/11/2026 08:56
        // alientostd@gmail.com
        double z1;

        // Creado por Israel Torres
        // El día 27/11/2026 08:56
        // alientostd@gmail.com
        double z2;

        // Creado por Israel Torres
        // El día 27/11/2026 08:56
        // alientostd@gmail.com
        Biquad();

        // Creado por Israel Torres
        // El día 27/11/2026 08:56
        // alientostd@gmail.com
        void clear();
    };

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    static constexpr int kChunk = 64;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    static constexpr int kFirTaps = 31;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    static constexpr int kFirHistory = kFirTaps - 1;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    void updateDerived();

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    void designFir();

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    void processWetChunk(const double* inL, const double* inR, int frames);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double warmSample(double x, int channel);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double coldSample(double x);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    static double softClip(double x);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    static double clipCurve(double x, double hard);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    static double sinc(double x);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    static double blackmanHarris(int n, int count);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    static void processBiquad(Biquad& bq, double& sample);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    static void setHighPass(Biquad& bq, double freq, double q, double fs);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    static void setLowPass(Biquad& bq, double freq, double q, double fs);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    static void setHighShelf(Biquad& bq, double freq, double gainDb, double q, double fs);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    static void pushHistory(double* history, const double* in, int frames);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    template <typename TIn, typename TOut>
    void processTyped(const TIn* inL, const TIn* inR, TOut* outL, TOut* outR, int frames);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double params_[kParamCount];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double sampleRate_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    bool prepared_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    bool warmActive_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    bool coldActive_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    bool hpActive_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    bool lpActive_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double warmDrive_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double warmMix_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double warmComp_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double warmBiasShape_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double warmDcR_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double warmLpCoef_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double warmDcX_[2];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double warmDcY_[2];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double warmLp_[2];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double coldDrive_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double coldMix_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double coldComp_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double coldHard_;

    // Creado por Israel Torres
    // El día 27/11/2026 09:09
    // alientostd@gmail.com
    double outputGain_;

    // Creado por Israel Torres
    // El día 27/11/2026 09:09
    // alientostd@gmail.com
    double outputGainTarget_;

    // Creado por Israel Torres
    // El día 27/11/2026 09:09
    // alientostd@gmail.com
    double outputGainCoef_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    Biquad hpL_[2];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    Biquad hpR_[2];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    Biquad lpL_[2];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    Biquad lpR_[2];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    Biquad preL_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    Biquad preR_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    Biquad deL_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    Biquad deR_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double fir_[kFirTaps];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double upHistoryL_[kFirHistory];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double upHistoryR_[kFirHistory];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double downHistoryL_[kFirHistory];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double downHistoryR_[kFirHistory];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double chunkInL_[kChunk + kFirHistory];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double chunkInR_[kChunk + kFirHistory];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double chunk2xL_[2 * kChunk + kFirHistory];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double chunk2xR_[2 * kChunk + kFirHistory];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double upL_[2 * kChunk];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double upR_[2 * kChunk];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double wetL_[kChunk];

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    double wetR_[kChunk];
};

} // namespace alientos
