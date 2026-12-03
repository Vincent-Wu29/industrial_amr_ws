param(
  [Parameter(Mandatory = $true)]
  [string]$Log
)

if (-not (Test-Path -LiteralPath $Log)) {
  @{ status = 'not_started' } | ConvertTo-Json -Compress
  return
}

# 从启动日志提取最近派发的用例和已写出 JSON 结果的用例。
$records = @()
$running = ''
foreach ($line in Get-Content -LiteralPath $Log) {
  if ($line.StartsWith('RUN ')) {
    $running = ($line -split ' -> ')[0]
  }

  # 日志仍在写入时，半条 JSON 记录留待下一次轮询解析。
  if ($line.StartsWith('{"scenario"')) {
    try {
      $records += ($line | ConvertFrom-Json -ErrorAction Stop)
    } catch { }
  }
}

$lastRecord = $records | Select-Object -Last 1
[ordered]@{
  recorded = $records.Count
  passed = @($records | Where-Object passed).Count
  last_dispatch = $running
  latest = $lastRecord | Select-Object scenario,seed,passed,collision_count,elapsed_sim_s
} | ConvertTo-Json -Depth 4 -Compress
