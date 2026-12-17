#ifndef QDOWNLOADER_H
#define QDOWNLOADER_H

#include <QObject>
#include <QMap>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>

class QDownloader : public QObject
{
    Q_OBJECT

public:
    explicit QDownloader(QObject *parent = nullptr);

    void clearTasks() ;
    void addTask(const QString & url, const QVariant & tag) ;
    void start() ;
    void skipSslWarnings(bool skip) ;
    int getTaskCount() const ;

private:
    bool skipsslwarnings ;
    QMap<QString,QVariant> tasks ;
    QStringList urls ;
    QNetworkAccessManager httpclient ;

private slots:
    void httpFinished(QNetworkReply * reply) ;
    void httpSslError(QNetworkReply * reply, const QList<QSslError> & list) ;
    void loadTopUrl() ;

signals:
    void taskCompleted(const QByteArray & data, const QString & url, const QVariant & tag) ;
    void taskFailed(const QString & errmsg, const QString & url, const QVariant & tag) ;
    void nextLoad(int tek, int all) ;
    void finishedAll() ;
};

#endif // QDOWNLOADER_H
