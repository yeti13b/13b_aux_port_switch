[CmdletBinding()]
param (
    [Parameter()]
    [int]
    $rpm,
    [Parameter()]
    [int]
    $fires_Per_Rev = 2,
    [Parameter()]
    [int]
    $round
)

$output = (1 / (0.0166667 * $rpm * $fires_Per_Rev)) * 1000 * 1000

if ($round) { $output = [math]::round($output,$round) }

return $output
