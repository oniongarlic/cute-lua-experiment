#include "hellolua.h"

#include <QMetaProperty>

#include <QDebug>

#include <QString>
#include <QVariant>
#include <QTimer>
#include <QPoint>
#include <QPointF>
#include <QVector3D>

HelloLua::HelloLua(QObject *parent)
    : QObject{parent}, m_timer(this)
{
    lua.open_libraries(sol::lib::base, sol::lib::string, sol::lib::os, sol::lib::math, sol::lib::coroutine);

    lua.new_usertype<HelloLua>("HelloLua",
                               // Constructor
                               sol::constructors<HelloLua()>(),
                               // Methods
                               "printString", [](HelloLua& self, const std::string& name) {
                                   self.sayHello(QString::fromStdString(name));
                               },
                               "printNumber", &HelloLua::sayHelloNumber,
                               "getNumber", &HelloLua::getNumbers,
                               "helloWorld", &HelloLua::sayHelloWorld,

                               "printVariant", &HelloLua::printVariant,

                               "startTimer", &HelloLua::startTimer,
                               "setTimerInterval", &HelloLua::setTimerInterval,
                               "stopTimer", &HelloLua::stopTimer
                               );

    lua.new_usertype<QString>("QString",
                              sol::constructors<QString(), QString(const char*)>(),
                              "toString", &QString::toStdString,
                              "toUtf8", [](const QString& qStr) { return qStr.toUtf8().toStdString(); }
                              );

    lua.new_usertype<QVariant>("QVariant",
                               sol::constructors<QVariant(), QVariant(const char*)>(),
                               "toString", [](const QVariant &v) { return v.toString().toStdString(); },
                               "toInt", [](const QVariant &v) { return v.toInt(); },
                               "toUInt", [](const QVariant &v) { return v.toUInt(); },
                               "toFloat", [](const QVariant &v) { return v.toReal(); },
                               "toBool", [](const QVariant &v) { return v.toBool(); }
                               );

    lua.new_usertype<QVector2D>("QVector2D",
                                sol::constructors<QVector2D(), QVector2D(float x, float y)>(),
                                "normalize", [](QVector2D &v) { v.normalize(); },
                                "normalized", [](QVector2D &v) { return v.normalized(); },
                                "setX", [](QVector2D &v, float x) { v.setX(x); },
                                "setY", [](QVector2D &v, float y) { v.setY(y); },
                                "length", [](QVector2D &v) { return v.length(); },
                                "dotProduct", [](QVector2D &v, QVector2D v1, QVector2D v2) { return v.dotProduct(v1, v2); },
                                "x", sol::property(&QVector2D::x, &QVector2D::setX),
                                "y", sol::property(&QVector2D::y, &QVector2D::setY),
                                "getX", [](const QVector2D &v) -> float { return v.x(); },
                                "getY", [](const QVector2D &v) -> float { return v.y(); }
                                );

    lua.new_usertype<QVector3D>("QVector3D",
                                sol::constructors<QVector3D(), QVector3D(float x, float y, float z)>(),
                                "normalize", [](QVector3D &v) { v.normalize(); },
                                "normalized", [](QVector3D &v) { return v.normalized(); },
                                "setX", [](QVector3D &v, float x) { return v.setX(x); },
                                "setY", [](QVector3D &v, float y) { return v.setY(y); },
                                "setZ", [](QVector3D &v, float z) { return v.setZ(z); },
                                "length", [](QVector3D &v) { return v.length(); },
                                "dotProduct", [](QVector3D &v, QVector3D &v1, QVector3D &v2) { return v.dotProduct(v1, v2); },
                                "x", [](const QVector3D &v) { return v.x(); },
                                "y", [](const QVector3D &v) { return v.y(); },
                                "z", [](const QVector3D &v) { return v.z(); }
                                );
    lua.new_usertype<QList<sol::table>>("TableList",
                                        sol::constructors<QList<sol::table>()>(),
                                        "clear", [](QList<sol::table> &v) { v.clear(); },
                                        "append", [](QList<sol::table> &v, sol::table t) { v.append(t); },
                                        "at", [](QList<sol::table> &v, int i) { return v.at(i); },
                                        "count", [](QList<sol::table> &v) { return v.count(); },
                                        "isEmpty", [](QList<sol::table> &v) { return v.isEmpty(); },
                                        "dump", [this](const QList<sol::table> &v) {
                                            for (qsizetype i=0;i<v.size();i++) {
                                                qDebug() << i;
                                                sol::table t=v.at(i);
                                                qDebug() << debugTable(t);
                                            }
                                        }
                                        );
    lua.new_usertype<QObject>("QObject",
                              sol::constructors<QObject()>(),
                              "property", &QObject::property
                              );

    lua["hl"]=this;
    lua["ticker"]=&m_timer;

    //lua["stuff"]=m_atable;

    m_timer.setInterval(1000);
    m_timer.setTimerType(Qt::PreciseTimer);

    lua.set_function("getProperty", [](QObject* obj, const std::string& propertyName) -> QVariant {
        return obj->property(propertyName.c_str());
    });

    lua.set_function("setProperty", [](QObject* obj, const std::string& propertyName, const QVariant& value) {
        obj->setProperty(propertyName.c_str(), value);
    });

    connect(&m_timer, &QTimer::timeout, this, &HelloLua::script_timer_cb);


}

HelloLua::~HelloLua()
{
    // lua.collect_garbage();

    qDebug() << "LUA ends here";
}

QString HelloLua::debugTable(sol::table &table)
{
    QString tmp;
    for (auto& pair : table) {
        sol::object key = pair.first;
        sol::object value = pair.second;

        tmp.append("[");

        switch (key.get_type()) {
        case sol::type::string:
            tmp.append(key.as<std::string>());
            break;
        case sol::type::number:
            tmp.append(QString::number(key.as<int>()));
            break;
        default:
            tmp.append("???????");
            break;
        }

        tmp.append("] == ");

        if (value.is<int>()) {
            tmp.append(QString::number(value.as<int>()));
        } else if (value.is<double>()) {
            tmp.append(QString::number(value.as<double>()));
        } else if (value.is<std::string>()) {
            tmp.append("'"+value.as<std::string>()+"'");
        } else if (value.is<bool>()) {
            tmp.append((value.as<bool>() ? "true" : "false"));
        } else if (value.is<sol::table>()) {
            tmp.append("{nested table}");
            sol::table t=value.as<sol::table>();
            tmp.append(debugTable(t));
        } else {
            tmp.append("?");
        }
        tmp.append("\n");
    }
    return tmp;
}

bool HelloLua::runScript(const QString &src)
{
    bool ret=true;
    lua.safe_script(src.toStdString(), [&ret, this](lua_State*, sol::protected_function_result pfr) {
        sol::error err = pfr;

        error=err.what();
        ret=false;

        qDebug() << "LUA Script failure:" << error;

        return pfr;
    });

    return ret;
}

void HelloLua::script_timer_cb()
{
    if (ticker_func.valid()) {
        ticker_func();
    } else {
        qWarning() << "Ticker active but no script function available, stopping.";
        m_timer.stop();
    }
}

bool HelloLua::setScript(const QString &src)
{
    bool ret=true;
    lua.safe_script(src.toStdString(), [&ret, this](lua_State*, sol::protected_function_result pfr) {
        sol::error err = pfr;

        error=err.what();
        ret=false;

        qDebug() << "LUA setup script failure:" << error;

        return pfr;
    });

    ticker_func = lua["script_ticker"];

    if (ticker_func.valid()) {
        qDebug() << "Script has timer function";
    } else {
        qDebug() << "No has timer function found";
    }

    return true;
}

void HelloLua::callFunction(const QString &func)
{
    sol::function f=lua[func.toStdString()];
    if (f.valid()) {
        f();
    } else {
        qWarning() << "Lua function not found:" << func;
    }
}

void HelloLua::lua_trigger(sol::coroutine *c, int milliseconds) {
    qDebug() << "Scheduling timer...";
    QTimer::singleShot(milliseconds, [c, this]() {
        qDebug() << "Schedule timer triggered!";
        if (c->runnable() && c->valid()) {
            qDebug() << "Resuming";
            auto value=c->call<int>();
            int ms=(int)value;
            qDebug() << ms;
            if ((int)value>0) {
                lua_trigger(c, ms);
            }
        } else {
            qDebug() << "Coroutine done" << c->runnable() << c->valid();
            m_coroutines.removeOne(c);
            delete c;
        }
    });
}

bool HelloLua::invokeCoroutine(const QString &func)
{
    qDebug() << "invokeCoroutine...";

    sol::coroutine *c=new sol::coroutine(lua[func.toStdString()]);

    if (c->runnable() && c->valid()) {
        m_coroutines.append(c);
        qDebug() << "Starting..." << c->runnable() << c->valid();
        lua_trigger(c, 1);
        qDebug() << "Done...";
        return true;
    }

    delete c;
    qWarning("no valid coroutine");
    return false;
}

void HelloLua::registerQObjectPropertySetter(QObject *obj, sol::table &luaObject, QMetaProperty &prop)
{
    std::string name = prop.name();
    std::string setter = "set_"+name;

    qDebug() << "Adding setter for " << name << setter << prop.typeId();

    switch (prop.typeId()) {
    case QMetaType::Bool:
    case QMetaType::Int:
        luaObject[setter] = [obj, name](sol::variadic_args args) {
            if (args.size()!=1) {
                qWarning() << "Setter takes only only one argument" << name;
                return false;
            }
            auto tmp=args.get<int>();
            return obj->setProperty(name.c_str(), tmp);
        };
        break;
    case QMetaType::Float:
    case QMetaType::Double:
        luaObject[setter] = [obj, name](sol::variadic_args args) {
            if (args.size()!=1) {
                qWarning() << "Setter takes only only one argument" << name;
                return false;
            }
            auto tmp=args.get<double>();
            return obj->setProperty(name.c_str(), tmp);
        };
        break;
    }
}

void HelloLua::registerQObjectProperties(QObject *obj, const QMetaObject* metaObject, std::string &name, sol::table &luaObject)
{
    for (int i = 0 /* metaObject->propertyOffset()*/; i < metaObject->propertyCount(); ++i) {
        QMetaProperty prop = metaObject->property(i);
        std::string name = prop.name();

        qDebug() << "Binding property" << i << prop.name() << prop.isScriptable() << prop.isReadable() << prop.isWritable() << metaObject->className() << prop.typeId();

        if (prop.isWritable()) {
            registerQObjectPropertySetter(obj, luaObject, prop);
        }

        switch (prop.typeId()) {
        case QMetaType::Bool:
        case QMetaType::Int:
            luaObject[name] = [obj, name]() {
                return obj->property(name.c_str()).toInt();
            };
            break;
        case QMetaType::UInt:
            luaObject[name] = [obj, name]() {
                return obj->property(name.c_str()).toUInt();
            };
            break;
        case QMetaType::Double:
            luaObject[name] = [obj, name]() {
                return obj->property(name.c_str()).toDouble();
            };
            break;
        case QMetaType::Float:
            luaObject[name] = [obj, name]() {
                return obj->property(name.c_str()).toDouble();
            };
            break;
        case QMetaType::QString:
            luaObject[name] = [obj, name]() -> std::string {
                return obj->property(name.c_str()).toString().toStdString();
            };
            break;
        case QMetaType::QVariant:
            luaObject[name] = [obj, name]() -> QVariant {                
                return obj->property(name.c_str());
            };
            break;
        case QMetaType::QColor:
            luaObject[name] = [obj, name]() -> std::string {
                return obj->property(name.c_str()).toString().toStdString();
            };
            break;
        case QMetaType::QPoint:
            luaObject[name] = [obj, name]() {
                QPoint p=obj->property(name.c_str()).toPoint();
                return p;
            };
            break;
        case QMetaType::QPointF:
            luaObject[name] = [obj, name]() {
                QPointF p=obj->property(name.c_str()).toPointF();
                return p;
            };
            break;
        case QMetaType::QVector2D:
            luaObject[name] = [obj, name]() {
                QVector2D p=obj->property(name.c_str()).value<QVector2D>();
                return p;
            };
            break;
        case QMetaType::QVector3D:
            luaObject[name] = [obj, name]() {
                QVector3D p=obj->property(name.c_str()).value<QVector3D>();
                return p;
            };
            break;
        default:
            qWarning() << "Unhandled property type" << prop.name() << prop.typeId();
            break;
        }
    }
}

void HelloLua::prepareArguments(sol::variadic_args &args, const QMetaMethod &method)
{
    int i=0;

    if (args.size()!=method.parameterCount()) {
        qWarning() << "Method " << method.name() << "  takes " << method.parameterCount() << "arguments";
        throw std::runtime_error("Invalid arguments, count does not match");
    }

    for (auto arg : args) {
        switch (arg.get_type()) {
        case sol::type::string:
            str[i] = QString::fromStdString(arg.as<std::string>());
            ma[i] = Q_ARG(QString, str[i]);
            break;
        case sol::type::number:
            if (method.parameterType(i)==QMetaType::Int) {
                ints[i]=arg.as<int>();
                ma[i] = Q_ARG(int, ints[i]);
            } else if (method.parameterType(i)==QMetaType::Double) {
                floats[i]=arg.as<float>();
                ma[i] = Q_ARG(double, floats[i]);
            } else if (method.parameterType(i)==QMetaType::QVariant) {
                vars[i] = QVariant(ints[i]);
                ma[i] = Q_ARG(QVariant, vars[i]);
            }
            break;
        case sol::type::boolean:
            bools[i]=arg.as<bool>();
            ma[i] = Q_ARG(bool, bools[i]);
            break;
        case sol::type::none:
        case sol::type::lua_nil:
        case sol::type::thread:
        case sol::type::function:
        case sol::type::userdata:
        case sol::type::lightuserdata:
        case sol::type::table:
        case sol::type::poly:
            qWarning() << "Don't know how to handle argument type" << (int)arg.get_type();
            throw std::runtime_error("Invalid arguments, unhandled lua type");
            break;
        }
        i++;
        if (i>10)
            break;
    }
}

void HelloLua::registerQObjectMethods(QObject *obj, const QMetaObject* metaObject, std::string &name, sol::table &luaObject)
{
    for (int i = 0; i < metaObject->methodCount(); ++i) {
        const QMetaMethod method = metaObject->method(i);

        if (!method.isValid())
            continue;

        // Only export public or invokable methods
        if ((method.methodType() == QMetaMethod::Method || method.methodType() == QMetaMethod::Slot) && method.access() == QMetaMethod::Public) {
            auto methodName = method.name().toStdString();

            qDebug() << "Exporting method" << i << method.name() << method.returnType() << method.parameterCount();

            switch (method.returnType()) {
            case QMetaType::Void:
                luaObject[methodName]=[&](sol::variadic_args args) -> void {
                    int intAnswer = 0;
                    QVariantList a;
                    bool r;

                    prepareArguments(args, method);

                    switch (method.parameterCount()) {
                    case 0:
                        r=QMetaObject::invokeMethod(obj, method.name().constData(), Qt::DirectConnection);
                        break;
                    case 1:
                        r=QMetaObject::invokeMethod(obj, method.name().constData(), Qt::DirectConnection, ma[0]);
                        break;
                    case 2:
                        r=QMetaObject::invokeMethod(obj, method.name().constData(), Qt::DirectConnection, ma[0], ma[1]);
                        break;
                    case 3:
                        r=QMetaObject::invokeMethod(obj, method.name().constData(), Qt::DirectConnection, ma[0], ma[1], ma[2]);
                        break;
                    case 4:
                        r=QMetaObject::invokeMethod(obj, method.name().constData(), Qt::DirectConnection, ma[0], ma[1], ma[2], ma[3]);
                        break;
                    case 5:
                        r=QMetaObject::invokeMethod(obj, method.name().constData(), Qt::DirectConnection, ma[0], ma[1], ma[2], ma[3], ma[4]);
                        break;
                    default:
                        qWarning() << "Can't handle "<< method.parameterCount();
                        break;
                    }
                    qDebug() << "invoked returned" << args.size() << method.name() << a << r;
                };
                break;
            case QMetaType::Int:
                luaObject[methodName]=[&](sol::variadic_args args) -> int {
                    int intAnswer = 0;                    
                    bool r;

                    prepareArguments(args, method);

                    switch (method.parameterCount()) {
                    case 0:
                        r=QMetaObject::invokeMethod(obj, method.name().constData(), Qt::DirectConnection, qReturnArg(intAnswer));
                        break;
                    case 1:
                        r=QMetaObject::invokeMethod(obj, method.name().constData(), Qt::DirectConnection, qReturnArg(intAnswer), ma[0]);
                        break;
                    case 2:
                        r=QMetaObject::invokeMethod(obj, method.name().constData(), Qt::DirectConnection, qReturnArg(intAnswer), ma[0], ma[1]);
                        break;
                    case 3:
                        r=QMetaObject::invokeMethod(obj, method.name().constData(), Qt::DirectConnection, qReturnArg(intAnswer), ma[0], ma[1], ma[2]);
                        break;
                    case 4:
                        r=QMetaObject::invokeMethod(obj, method.name().constData(), Qt::DirectConnection, qReturnArg(intAnswer), ma[0], ma[1], ma[2], ma[3]);
                        break;
                    default:
                        qWarning() << "Can't handle "<< method.parameterCount();
                        break;
                    }
                    qDebug() << "invoked returned" << method.name() << r << intAnswer;
                    return intAnswer;
                };
                break;
            case QMetaType::QString:
                luaObject[methodName]=[obj, method, this](sol::variadic_args args) {
                    QString strAnswer;
                    bool r;

                    prepareArguments(args, method);

                    switch (method.parameterCount()) {
                    case 0:
                        r=QMetaObject::invokeMethod(obj, method.name().constData(), Qt::DirectConnection, qReturnArg(strAnswer));
                        break;
                    case 1:
                        r=QMetaObject::invokeMethod(obj, method.name().constData(), Qt::DirectConnection, qReturnArg(strAnswer), ma[0]);
                        break;
                    case 2:
                        r=QMetaObject::invokeMethod(obj, method.name().constData(), Qt::DirectConnection, qReturnArg(strAnswer), ma[0], ma[1]);
                        break;
                    case 3:
                        r=QMetaObject::invokeMethod(obj, method.name().constData(), Qt::DirectConnection, qReturnArg(strAnswer), ma[0], ma[1], ma[2]);
                        break;
                    case 4:
                        r=QMetaObject::invokeMethod(obj, method.name().constData(), Qt::DirectConnection, qReturnArg(strAnswer), ma[0], ma[1], ma[2], ma[3]);
                        break;
                    }
                    qDebug() << "invoked returned" << method.name() << r << strAnswer;
                    sol::object a;
                    return sol::make_object(lua, strAnswer.toStdString());
                };
                break;
            default:
                qWarning() << "Not exporting, unhandled return type" << method.name() << method.returnType();
                break;
            }
        }
    }
}

void HelloLua::registerQObject(QObject *obj, bool propterties, bool methods)
{
    const QMetaObject* metaObject = obj->metaObject();
    auto oname=obj->objectName().toStdString();

    sol::table luaObject = lua.create_table();

    m_registered.append(luaObject);

    qDebug() << "Object" << oname;

    if (propterties) {
        registerQObjectProperties(obj, metaObject, oname, luaObject);
    }

    if (methods) {
        registerQObjectMethods(obj, metaObject, oname, luaObject);
    }

    lua.set(oname, luaObject);
}

// void ploop() {
//     lua.set_function(luaMethodName, [=](sol::variadic_args args) -> QVariant {
//         // Prepare arguments for the method call
//         QList<QVariant> qargs;
//         for (auto arg : args) {
//             qargs.append(QVariant::fromValue(arg.as<QString>().toStdString().c_str()));
//         }

//         // Call the method dynamically
//         QVariant returnValue;
//         if (qargs.empty()) {
//             QMetaObject::invokeMethod(obj, method.name(), Qt::DirectConnection, rc);
//         } else {
//             QMetaObject::invokeMethod(obj, method.name(), Qt::DirectConnection, rc, Q_ARG(QVariantList, qargs));
//         }

//         if (method.returnType() == QMetaType::Bool)
//             return boolAnswer;
//         else if (method.returnType() == QMetaType::Int)
//             return intAnswer;
//         else if (method.returnType() == QMetaType::QString)
//             return strAnswer;
//         else if (method.returnType() == QMetaType::QVariant)
//             return varAnswer;
//         return true;
//     });
// }

void HelloLua::sayHello(QString name) {
    qDebug() << "Hello from Qt:" << name;
}

void HelloLua::sayHelloWorld()
{
    qDebug() << "Hello World from Qt!";
}

void HelloLua::sayHelloNumber(int n)
{
    qDebug() << "Hello " << n;
}

void HelloLua::sayHelloNumbers(int n, float f)
{
    qDebug() << "Hello " << n << f;
}

int HelloLua::getNumbers(int n)
{
    return n*n;
}

void HelloLua::printVariant(const QVariant src)
{
    qDebug() << src;    
}

void HelloLua::startTimer()
{
    m_timer.start();
}

void HelloLua::stopTimer()
{
    m_timer.stop();
}

void HelloLua::setTimerInterval(int msec)
{
    m_timer.setInterval(msec);
}
