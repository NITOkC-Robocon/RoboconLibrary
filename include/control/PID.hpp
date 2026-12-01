#pragma once

struct PID_gain {  //ゲイン
    float kp;
    float ki;
    float kd;
};
 
struct Range {  //値の範囲
    float high;
    float low;
};
 
struct state {  //PID計算値
    float target;
    float now;
    float prev_error;
    float integral;
};
 
struct PID_state {
    PID_gain gain;
    Range integral_width;   //積分値の範囲
    Range pwm_width;        //pwm出力値の範囲
    state calc_value;        //計算値の保管
    float dt;               //計測間隔（単位[sec]）
};


#pragma once

class PID {
private:
    // PIDゲイン
    float kp = 0.0f;
    float ki = 0.0f;
    float kd = 0.0f;

    // 制御周期 [s]
    float dt = 0.01f;

    // 積分範囲
    float integral_min = -1000000.0f;
    float integral_max =  1000000.0f;

    // 出力範囲
    float output_min = -1000000.0f;
    float output_max =  1000000.0f;

    // 計算状態
    float integral = 0.0f;
    float prev_error = 0.0f;

    // 前回偏差の有無
    bool has_prev_error = false;

    // 内部計算
    float calculate_error(float target, float now);
    float calculate_integral(float error);
    float calculate_derivative(float error);

public:
    // 制御周期の設定
    void set_calc_period_ms(float period_ms);
    void set_calc_period_us(float period_us);

    // PIDゲインの設定
    void set_gain(float kp, float ki, float kd);

    // 積分範囲の設定
    void set_integral_limit(float min, float max);

    // 出力範囲の設定
    void set_output_limit(float min, float max);

    // PID演算
    float calculate(float target, float now, float ff = 0.0f);

    // 計算状態のリセット
    void reset();
};
