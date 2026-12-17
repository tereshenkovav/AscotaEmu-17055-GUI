#include "qdownloader.h"

QDownloader::QDownloader(QObject *parent) : QObject(parent),
  skipsslwarnings(false)
{
    connect( &httpclient, SIGNAL(finished(QNetworkReply*)), SLOT(httpFinished(QNetworkReply*)));
    connect( &httpclient, SIGNAL(sslErrors(QNetworkReply*, const QList<QSslError> &)),
             this,SLOT(httpSslError(QNetworkReply*, const QList<QSslError> &))) ;
}

void QDownloader::clearTasks()
{
    tasks.clear() ;
    urls.clear() ;
}

void QDownloader::addTask(const QString &url, const QVariant &tag)
{
    if (!tasks.contains(url)) {
        tasks.insert(url,tag) ;
        urls.append(url) ;
    }
}

void QDownloader::start()
{    
    emit loadTopUrl() ;
}

void QDownloader::skipSslWarnings(bool skip)
{
    skipsslwarnings = skip ;
}

int QDownloader::getTaskCount() const
{
    return urls.count() ;
}

void QDownloader::httpFinished(QNetworkReply *reply)
{
    if (reply->error()==QNetworkReply::NoError)
        emit taskCompleted(reply->readAll(),reply->url().toString(),reply->property("tag")) ;
    else
        emit taskFailed(reply->errorString(),reply->url().toString(),reply->property("tag")) ;

    reply->deleteLater();

    if (urls.length()>0) emit loadTopUrl() ; else emit finishedAll() ;
}

void QDownloader::httpSslError(QNetworkReply *reply, const QList<QSslError> &list)
{
    if (skipsslwarnings) reply->ignoreSslErrors() ;
    /*else {
        QStringList errors ;
        foreach(auto err, list)
            errors.append(err.errorString()) ;
        emit taskFailed(errors.join("\n"),reply->url().toString(),reply->property("tag")) ;
    }*/
}

void QDownloader::loadTopUrl()
{
    emit nextLoad(tasks.count()-urls.count(),tasks.count()) ;
    QNetworkReply * reply = httpclient.get(QNetworkRequest(QUrl(urls.first())));
    reply->setProperty("tag",tasks[urls.first()]) ;
    urls.removeFirst() ;
}
