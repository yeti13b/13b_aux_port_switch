[CmdletBinding()]
param (
    [Parameter()]
    [int]
    $rpm,
    [Parameter()]
    [int]
    $fires_Per_Rev = 2 
)

$output = (1 / (0.0166667 * $rpm * $fires_Per_Rev)) * 1000 * 1000

return $output