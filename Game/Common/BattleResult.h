/*
    @file   BattleResult.h
    @brief  賞牌の結果を保持する列挙体
    @author 鈴木蒼良
    @date   2026年12月8日
*/
#pragma once


// 戦闘結果
enum class BattleResult
{
    None,       // 決着前
    PlayerWin,  // Bossを倒した
    PlayerLose, // Playerが倒れた
};