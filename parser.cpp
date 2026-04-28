#include "parser.h"
#include <QProcess>
#include <QFileInfo>
#include <QRegularExpression>
#include <QDebug>
#include <QSysInfo>

Parser::Parser(QObject *parent) : QObject(parent)
{
}

QStringList Parser::parseBinary(const QString &filePath)
{
    QStringList symbols;
    QFileInfo fileInfo(filePath);
    
    if (!fileInfo.exists()) {
        emit logMessage("Error: File does not exist: " + filePath);
        return symbols;
    }

    QString osType = QSysInfo::productType();
    QString cmd;
    QStringList args;
    bool isWindows = false;

    // Detect OS and choose the appropriate tool
    if (osType == "windows") {
        isWindows = true;
        // Check if dumpbin is available
        QProcess checkDumpbin;
        checkDumpbin.start("dumpbin", QStringList() << "/?");
        checkDumpbin.waitForFinished();
        
        if (checkDumpbin.error() == QProcess::UnknownError) {
            cmd = "dumpbin";
            args << "/EXPORTS" << filePath;
            emit logMessage("Using 'dumpbin' to extract exports...");
        } else {
            // Fallback to objdump
            cmd = "objdump";
            args << "-p" << filePath;
            emit logMessage("dumpbin not found. Falling back to 'objdump'...");
        }
    } else {
        // Assume Linux / Unix
        cmd = "nm";
        args << "-D" << filePath;
        emit logMessage("Using 'nm -D' to extract exports...");
    }

    QProcess process;
    process.start(cmd, args);
    process.waitForFinished(-1); // Wait indefinitely

    if (process.error() != QProcess::UnknownError || process.exitStatus() != QProcess::NormalExit || process.exitCode() != 0) {
        emit logMessage("Command failed to execute: " + cmd);
        emit logMessage(process.readAllStandardError());
        return symbols;
    }

    QString output = QString::fromLocal8Bit(process.readAllStandardOutput());
    QStringList lines = output.split('\n', Qt::SkipEmptyParts);

    // Parse output based on the tool
    if (cmd == "dumpbin") {
        bool inExports = false;
        QRegularExpression regex(R"(^\s*\d+\s+[A-Fa-f0-9]+\s+[A-Fa-f0-9]+\s+([a-zA-Z0-9_@]+))");
        for (const QString &line : lines) {
            if (line.contains("ordinal hint RVA      name")) {
                inExports = true;
                continue;
            }
            if (inExports && line.trimmed().isEmpty()) {
                // Next empty line usually ends the exports section
                inExports = false;
            }
            if (inExports) {
                QRegularExpressionMatch match = regex.match(line);
                if (match.hasMatch()) {
                    symbols.append(match.captured(1));
                }
            }
        }
    } else if (cmd == "objdump") {
        // objdump -p output format for PE
        // [Ordinal/Name Pointer] Table
        //      [   3] AcquireSRWLockExclusive
        bool inExports = false;
        QRegularExpression regex(R"(\[\s*\d+\]\s+([a-zA-Z0-9_@]+))");
        for (const QString &line : lines) {
            if (line.contains("[Ordinal/Name Pointer] Table")) {
                inExports = true;
                continue;
            }
            if (inExports && line.trimmed().isEmpty()) {
                inExports = false;
            }
            if (inExports) {
                QRegularExpressionMatch match = regex.match(line);
                if (match.hasMatch()) {
                    symbols.append(match.captured(1));
                }
            }
        }
    } else if (cmd == "nm") {
        // nm -D output format
        // 0000000000001234 T MyFunction
        QRegularExpression regex(R"(^[0-9a-fA-F]*\s+[T|D|B|R]\s+([a-zA-Z0-9_@]+))");
        for (const QString &line : lines) {
            QRegularExpressionMatch match = regex.match(line);
            if (match.hasMatch()) {
                symbols.append(match.captured(1));
            }
        }
    }

    emit logMessage(QString("Extracted %1 symbols.").arg(symbols.size()));
    return symbols;
}
