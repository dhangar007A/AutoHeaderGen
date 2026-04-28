#ifndef PARSER_H
#define PARSER_H

#include <QString>
#include <QStringList>
#include <QObject>

class Parser : public QObject
{
    Q_OBJECT
public:
    explicit Parser(QObject *parent = nullptr);

    // Parses the given binary file, returning a list of exported symbols.
    // Emits log messages during the process.
    QStringList parseBinary(const QString &filePath);

signals:
    void logMessage(const QString &msg);
};

#endif // PARSER_H
