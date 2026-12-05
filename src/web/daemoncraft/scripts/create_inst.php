<?php
error_log('CMD: ' . $cmd);

if ($_SERVER['REQUEST_METHOD'] !== 'POST') {
    http_response_code(405);
    exit('Method not allowed');
}

// Validate and normalize inputs
$instName = trim($_POST['instance_name'] ?? '');
$edition  = $_POST['edition'] ?? '';
$version  = trim($_POST['version'] ?? '');
$mod      = $_POST['mod'] ?? '';
$min      = filter_var($_POST['min'] ?? null, FILTER_VALIDATE_INT, ['options' => ['min_range' => 128]]);
$max      = filter_var($_POST['max'] ?? null, FILTER_VALIDATE_INT, ['options' => ['min_range' => 128]]);
$start    = ($_POST['start'] ?? 'n') === 'y' ? 'y' : 'n';

$allowedEditions = ['java', 'bedrock'];
$allowedMods     = ['vanilla', 'forge', 'fabric', 'neoforge', 'quilt'];

if (
    $instName === '' ||
    !preg_match('/^[A-Za-z0-9 _.-]{1,64}$/', $instName) ||
    !in_array($edition, $allowedEditions, true) ||
    !preg_match('/^[A-Za-z0-9._-]{1,20}$/', $version) ||
    !in_array($mod, $allowedMods, true) ||
    $min === false ||
    $max === false ||
    $min > $max
) {
    http_response_code(400);
    exit('Invalid instance parameters.');
}

// Use an explicit path for the instances directory rather than a fragile relative path
$storePath = '../';

$cmd = sprintf(
    'sudo -n /usr/sbin/daemoncraft -m --create %s %s %s %s %d %d',
    escapeshellarg($instName),
    escapeshellarg($edition),
    escapeshellarg($version),
    escapeshellarg($mod),
    $min,
    $max
);

$output = [];
$exitCode = 0;

exec($cmd . ' 2>&1', $output, $exitCode);

if ($exitCode !== 0) {
    http_response_code(500);
    echo '<pre>' . htmlspecialchars(implode(PHP_EOL, $output)) . '</pre>';
    exit;
}

// Optional: trigger start if requested and daemoncraft does not already start on --create
if ($start === 'y') {
    $startCmd = sprintf(
        'sudo daemoncraft -s %s --start %s',
        escapeshellarg($storePath),
        escapeshellarg($instName)
    );
    exec($startCmd . ' 2>&1');
}

// Redirect back to the instances view (Post/Redirect/Get avoids duplicate form submits on refresh)
header('Location: ../instances/');
exit;