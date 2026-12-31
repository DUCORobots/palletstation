// 站运行状态
export enum StationStatus {
  INIT   = 0, // 初始化（Init）
  REDY   = 1, // 待机（Ready）
  ERROR  = 2, // 故障（Error）
  Reset  = 3, // 复位（Reset）
  Runing = 4, // 运行中（Runing）
  Pause  = 5  // 暂停（Pause）
}
// 单垛状态
export enum StackState {
  Full = 0, // 等待清垛（Full）
  Clear = 1, // 等待开始（Clear）
  Running = 2, // 码垛中（Running）
  Ready = 3  // 待机（Ready）
}

// 机器人操作模式
export const RobotMode = {
  Manual  : 0,
  Auto    : 1
}

// 机器人状态
export enum RobotState {
  Start       = 0,
  Initialize  = 1,
  Logout      = 2,
  Login       = 3,
  PowerOff    = 4,
  Disable     = 5,
  Enable      = 6,
  TaskUpdate  = 7
}

// 程序状态
export enum ProgramState {
  Stopped     = 0,
  Stopping    = 1,
  Running     = 2,
  Paused      = 3,
  Pausing     = 4,
  TaskRunning = 5
}

// 安全状态
export enum SafetyState {
  Init     = 0,
  Wait     = 2,
  Config   = 3,
  Run      = 5,
  Reduce   =12,
  SS2      = 7,
  SS1      = 8,
  SS0      = 9,
  Boot     = 13,
  Recovery = 6,
  Fail     = 14,
  ArmBoot  = 15
}