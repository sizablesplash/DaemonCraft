<?php
if ($_SERVER['REQUEST_METHOD'] !== 'POST') {
    header('Location: ../instances/');
    exit;
}

// Adjust this to match where your instance folders actually live
$instances_root = realpath('../instances');
if ($instances_root === false) {
    http_response_code(500);
    exit('Instances root directory not found.');
}

$raw_name = trim($_POST['instance_name'] ?? '');

// Only allow safe folder characters (letters, numbers, underscore, hyphen)
if ($raw_name === '' || !preg_match('/^[A-Za-z0-9_-]+$/', $raw_name)) {
    http_response_code(400);
    exit('Invalid instance name.');
}

$target_path = $instances_root . DIRECTORY_SEPARATOR . $raw_name;
$real_target = realpath($target_path);

if ($real_target === false || !is_dir($real_target)) {
    http_response_code(404);
    exit('Instance directory does not exist.');
}

// Guardrail: ensure the resolved path is strictly inside $instances_root (never $instances_root itself)
$prefix = rtrim($instances_root, DIRECTORY_SEPARATOR) . DIRECTORY_SEPARATOR;
if (strpos($real_target . DIRECTORY_SEPARATOR, $prefix) !== 0 || $real_target === $instances_root) {
    http_response_code(403);
    exit('Refusing to delete outside instances directory.');
}

// Optional check: warn/block if PID file points to a live process
$pid_file = $real_target . DIRECTORY_SEPARATOR . $raw_name . '.pid';
if (is_file($pid_file)) {
    $pid = (int)trim((string)file_get_contents($pid_file));
    if ($pid > 0 && function_exists('posix_kill') && @posix_kill($pid, 0)) {
        http_response_code(409);
        exit('Instance is currently running. Stop it before deleting.');
    }
}

function delete_dir_recursive(string $dir): bool
{
    $items = new RecursiveIteratorIterator(
        new RecursiveDirectoryIterator($dir, RecursiveDirectoryIterator::SKIP_DOTS),
        RecursiveIteratorIterator::CHILD_FIRST
    );

    foreach ($items as $item) {
        $path = $item->getPathname();
        if ($item->isLink() || !$item->isDir()) {
            if (!@unlink($path)) {
                return false;
            }
        } else {
            if (!@rmdir($path)) {
                return false;
            }
        }
    }

    return @rmdir($dir);
}

if (!delete_dir_recursive($real_target)) {
    $err = error_get_last();
    http_response_code(500);
    error_log('Failed to delete instance dir ' . $real_target . ': ' . ($err['message'] ?? 'unknown'));
    exit('Failed to delete instance directory.');
}

header('Location: ../instances/');
exit;