#pragma once

#ifndef RotaryEncoder_H
#define RotaryEncoder_H

#include "core/PinMap.hpp"
#include "driver/interrupt/InterruptIn.hpp"


/**
 * @brief ロータリーエンコーダ用クラス
 *
 * クラス定義： RotaryEncoder encoder(PIN_A, PIN_B);
 * 
 * <オブジェクト生成例>
 * 
 * RotaryEncoder encoder(PA_0, PA_1);
 * 
 * 
 * RotaryEncoder encoder[2] = {
 * 
 * 　　　{PA_0, PA_1}, 
 * 
 * 　　　{PA_2, PA_3}
 * 
 * };
 */
class RotaryEncoder {
        friend void isr(void* obj);
    private:
        InterruptIn _PIN_A;
        InterruptIn _PIN_B;
        int count;
        unsigned char pos;
        float PPR;
        int prev_count = 0;
        
        // count
        void Proccessing(void);
    public:
        RotaryEncoder(PinName PIN_A, PinName PIN_B);
        
        /**
         * @brief 分解能：PPR（Pulses Per Revolution）を設定する
         * 
         * <使用例>
         * 
         * encoder.Set_PPR(2048);
         * 
         * @param PPR 設定したいPPR値
         */
        void Set_PPR(float PPR);

        /**
         * @brief カウントをリセットする
         * 
         * <使用例>
         * 
         * encoder.Reset();
         */
        void Reset(void);

        /**
         * @brief カウントを取得する
         * 
         * <使用例>
         * 
         * int count = encoder.Get_Count();
         * 
         * @return int カウント値
         */
        int Get_Count(void);

        /**
         * @brief RPM（Revolutions Per Minute）を取得する
         * 
         * <使用例>
         * 
         * float rpm = encoder.Get_Rpm(100);
         * 
         * @param interval_ms 計測間隔（ms）
         * @return float RPM値
         */
        float Get_Rpm(float interval_ms);

        /**
         * @brief 円周を取得する
         * 
         * <使用例>
         * 
         * // 直径100、分解能2048のとき
         * 
         * double circumference = encoder.Get_Circumference(100, 2048); 
         * 
         * @param Diameter 直径
         * @param Resolution 分解能
         * @return double 円周
         */
        double Get_Circumference(int Diameter, int Resolution);
};

#endif
