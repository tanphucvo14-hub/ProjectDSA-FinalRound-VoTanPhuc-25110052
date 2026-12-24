# Independent validation for the Week 3 100,000-record CSV workload.
# Run from the repository root in Windows PowerShell:
#   .\scripts\validate_record_workload.ps1

$ErrorActionPreference = "Stop"
$inputPath = ".\results\log-records-100k.csv"
$outputDir = ".\results"
$prefix = "week3-final-15col"
$expectedRecords = 100000

if (-not (Test-Path -LiteralPath $inputPath)) {
    throw "Input CSV not found: $inputPath"
}

$inputRows = @(Import-Csv -LiteralPath $inputPath)
if ($inputRows.Count -ne $expectedRecords) {
    throw "Expected $expectedRecords input rows, found $($inputRows.Count)."
}

$inputById = @{}
foreach ($row in $inputRows) {
    if ($inputById.ContainsKey([string]$row.id)) {
        throw "Duplicate ID in input: $($row.id)"
    }
    $inputById[[string]$row.id] = "$($row.timestamp_ms)|$($row.severity)|$($row.message)"
}

$files = @(Get-ChildItem -LiteralPath $outputDir -File -Filter "${prefix}_*_run*.csv" | Sort-Object Name)
if ($files.Count -ne 15) {
    throw "Expected 15 algorithm output files, found $($files.Count)."
}

$results = foreach ($file in $files) {
    Write-Host "Validating $($file.Name)..."
    $rows = @(Import-Csv -LiteralPath $file.FullName)

    $seen = @{}
    $duplicates = 0
    $unknown = 0
    $changed = 0
    $sorted = $true
    $previousTimestamp = [long]::MinValue
    $previousId = [long]::MinValue

    foreach ($row in $rows) {
        $id = [string]$row.id

        if ($seen.ContainsKey($id)) {
            $duplicates++
        } else {
            $seen[$id] = $true
        }

        if (-not $inputById.ContainsKey($id)) {
            $unknown++
            continue
        }

        $expected = $inputById[$id]
        $actual = "$($row.timestamp_ms)|$($row.severity)|$($row.message)"
        if ($actual -cne $expected) {
            $changed++
        }

        try {
            $timestamp = [long]$row.timestamp_ms
            $numericId = [long]$row.id
        } catch {
            $sorted = $false
            continue
        }

        if (($timestamp -lt $previousTimestamp) -or
            (($timestamp -eq $previousTimestamp) -and ($numericId -lt $previousId))) {
            $sorted = $false
        }

        $previousTimestamp = $timestamp
        $previousId = $numericId
    }

    $missing = $expectedRecords - $seen.Count
    $countOK = ($rows.Count -eq $expectedRecords)
    $passed = $countOK -and ($missing -eq 0) -and ($duplicates -eq 0) -and
              ($unknown -eq 0) -and ($changed -eq 0) -and $sorted

    [PSCustomObject]@{
        File = $file.Name
        Records = $rows.Count
        UniqueIDs = $seen.Count
        MissingIDs = $missing
        DuplicateIDs = $duplicates
        UnknownIDs = $unknown
        ChangedRecords = $changed
        SortKeyTimestampThenID = $sorted
        Passed = $passed
    }
}

$evidenceDir = ".\evidence\week-3\windows"
New-Item -ItemType Directory -Force -Path $evidenceDir | Out-Null

$validationCsv = Join-Path $evidenceDir "output-validation-15col.csv"
$reportPath = Join-Path $evidenceDir "output-validation-15col-report.txt"
$results | Export-Csv -LiteralPath $validationCsv -NoTypeInformation -Encoding UTF8

$passedCount = @($results | Where-Object { $_.Passed }).Count
$failedCount = $results.Count - $passedCount
$report = @(
    "WEEK 3 - REVISED 15-COLUMN WINDOWS OUTPUT VALIDATION"
    "==================================================="
    "Date: $(Get-Date -Format 'yyyy-MM-dd HH:mm:ss')"
    "Input: $inputPath"
    "Input records: $($inputRows.Count)"
    "Output files: $($files.Count)"
    "Passed: $passedCount"
    "Failed: $failedCount"
    ""
    "Checks per output:"
    "- Exactly 100,000 records"
    "- No missing, duplicate, or unknown IDs"
    "- Full timestamp, severity, and message preservation by ID"
    "- Non-decreasing (timestamp_ms, id) order"
    ""
    "Overall result: $(if ($failedCount -eq 0) { 'ALL OUTPUTS PASSED' } else { 'VALIDATION FAILED' })"
)
$report | Set-Content -LiteralPath $reportPath -Encoding UTF8

$results | Format-Table -AutoSize
Write-Host "Passed: $passedCount / $($results.Count)"
Write-Host "Failed: $failedCount"
Write-Host "CSV evidence: $validationCsv"
Write-Host "Report: $reportPath"

if ($failedCount -gt 0) {
    throw "Independent validation failed for $failedCount output file(s)."
}
