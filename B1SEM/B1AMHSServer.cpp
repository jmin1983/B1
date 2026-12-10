//
// B1AMHSServer.cpp
//
// Library: B1SEM
// Package: AMHS
// Module:  B1SEM
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "B1SEM.h"
#include "B1AMHSServer.h"
#include "B1AMHSServerSession.h"
#include "B1AMHSTransferCommand.h"

#include <B1SECS2/B1HSMSMessage.h>
#include <B1SEM/B1AMHSCarrierTransferStateRepository.h>
#include <B1SEM/B1AMHSPortStateRepository.h>
#include <B1SEM/B1AMHSStorageLocationStateRepository.h>
#include <B1SEM/B1AMHSTSSCStateRepository.h>
#include <B1SEM/B1AMHSVehicleStateRepository.h>

using namespace BnD;

B1AMHSServer::B1AMHSServer(uint16 deviceID, B1GEMConsts::COMM_STATE initialCommState, B1GEMConsts::CONTROL_STATE initialControlState)
    : B1GEMServer(deviceID, initialCommState, initialControlState)
{
}

B1AMHSServer::~B1AMHSServer()
{
}

auto B1AMHSServer::implInitializeCarrierTransferStateRepository() -> std::shared_ptr<B1AMHSCarrierTransferStateRepository>
{
    return std::shared_ptr<B1AMHSCarrierTransferStateRepository>();
}

auto B1AMHSServer::implInitializePortStateRepository() -> std::shared_ptr<B1AMHSPortStateRepository>
{
    return std::shared_ptr<B1AMHSPortStateRepository>();
}

auto B1AMHSServer::implInitializeStorageLocationStateRepository() -> std::shared_ptr<B1AMHSStorageLocationStateRepository>
{
    return std::shared_ptr<B1AMHSStorageLocationStateRepository>();
}

auto B1AMHSServer::implInitializeTSSCStateRepository() -> std::shared_ptr<B1AMHSTSSCStateRepository>
{
    auto repository = std::make_shared<B1AMHSTSSCStateRepository>();
    repository->initialize(this);
    return repository;
}

auto B1AMHSServer::implInitializeVehicleStateRepository() -> std::shared_ptr<B1AMHSVehicleStateRepository>
{
    return std::shared_ptr<B1AMHSVehicleStateRepository>();
}

B1BaseServerSession* B1AMHSServer::createSession(B1ServerSocket* serverSocket)
{
    return new B1AMHSServerSession(serverSocket, this, _deviceID, this,
                                   B1HSMSMessage::TIME_OUT_DEFAULT_T3,
                                   B1HSMSMessage::TIME_OUT_DEFAULT_T6,
                                   B1HSMSMessage::TIME_OUT_DEFAULT_T7,
                                   B1HSMSMessage::TIME_OUT_DEFAULT_T8,
                                   B1HSMSMessage::TIME_OUT_DEFAULT_LINK_TEST);
}

bool B1AMHSServer::implInitialize(int32 port)
{
    if (B1GEMServer::implInitialize(port) != true) {
        return false;
    }
    _carrierTransferStateRepository = implInitializeCarrierTransferStateRepository();
    _portStateRepository = implInitializePortStateRepository();
    _storageLocationStateRepository = implInitializeStorageLocationStateRepository();
    _tsscStateRepository = implInitializeTSSCStateRepository();
    _vehicleStateRepository = implInitializeVehicleStateRepository();

    if (_tsscStateRepository) {
        _tsscStateRepository->setSystemStateInit();
        _tsscStateRepository->setSystemStatePaused();
    }
    return true;
}

void B1AMHSServer::implFinalize()
{
    if (_carrierTransferStateRepository) {
        _carrierTransferStateRepository->finalize();
        _carrierTransferStateRepository.reset();
    }
    if (_portStateRepository) {
        _portStateRepository->finalize();
        _portStateRepository.reset();
    }
    if (_storageLocationStateRepository) {
        _storageLocationStateRepository->finalize();
        _storageLocationStateRepository.reset();
    }
    if (_tsscStateRepository) {
        _tsscStateRepository->finalize();
        _tsscStateRepository.reset();
    }
    if (_vehicleStateRepository) {
        _vehicleStateRepository->finalize();
        _vehicleStateRepository.reset();
    }
    B1GEMServer::implFinalize();
}

bool B1AMHSServer::setCarrierStateWaitIn(int64 taskID)
{
    return _carrierTransferStateRepository ? _carrierTransferStateRepository->setCarrierStateWaitIn(taskID) : false;
}

bool B1AMHSServer::setCarrierStateTransferring(int64 taskID)
{
    return _carrierTransferStateRepository ? _carrierTransferStateRepository->setCarrierStateTransferring(taskID) : false;
}

bool B1AMHSServer::setCarrierStateCompleted(int64 taskID)
{
    return _carrierTransferStateRepository ? _carrierTransferStateRepository->setCarrierStateCompleted(taskID) : false;
}

bool B1AMHSServer::setCarrierStateWaitOut(int64 taskID)
{
    return _carrierTransferStateRepository ? _carrierTransferStateRepository->setCarrierStateWaitOut(taskID) : false;
}

bool B1AMHSServer::setCarrierStateNone(int64 taskID)
{
    return _carrierTransferStateRepository ? _carrierTransferStateRepository->setCarrierStateNone(taskID) : false;
}

bool B1AMHSServer::setCarrierStateAlternate(int64 taskID)
{
    return _carrierTransferStateRepository ? _carrierTransferStateRepository->setCarrierStateAlternate(taskID) : false;
}

bool B1AMHSServer::setTransferCommandStateQueued(int64 taskID)
{
    return _carrierTransferStateRepository ? _carrierTransferStateRepository->setTransferCommandStateQueued(taskID) : false;
}

bool B1AMHSServer::setTransferCommandStateWaiting(int64 taskID)
{
    return _carrierTransferStateRepository ? _carrierTransferStateRepository->setTransferCommandStateWaiting(taskID) : false;
}

bool B1AMHSServer::setTransferCommandStateTransferring(int64 taskID)
{
    return _carrierTransferStateRepository ? _carrierTransferStateRepository->setTransferCommandStateTransferring(taskID) : false;
}

bool B1AMHSServer::setTransferCommandStateCanceling(int64 taskID)
{
    return _carrierTransferStateRepository ? _carrierTransferStateRepository->setTransferCommandStateCanceling(taskID) : false;
}

bool B1AMHSServer::setTransferCommandStateNone(int64 taskID)
{
    return _carrierTransferStateRepository ? _carrierTransferStateRepository->setTransferCommandStateNone(taskID) : false;
}

bool B1AMHSServer::setTransferCommandStatePaused(int64 taskID)
{
    return _carrierTransferStateRepository ? _carrierTransferStateRepository->setTransferCommandStatePaused(taskID) : false;
}

bool B1AMHSServer::setTransferCommandStateAborting(int64 taskID)
{
    return _carrierTransferStateRepository ? _carrierTransferStateRepository->setTransferCommandStateAborting(taskID) : false;
}

void B1AMHSServer::setPortStateInService(int32 portID)
{
    if (_portStateRepository) {
        _portStateRepository->setPortStateInService(portID);
    }
}

void B1AMHSServer::setPortStateOutOfService(int32 portID)
{
    if (_portStateRepository) {
        _portStateRepository->setPortStateOutOfService(portID);
    }
}

bool B1AMHSServer::isPortStateInService(int32 portID) const
{
    return _portStateRepository ? _portStateRepository->isPortStateInService(portID) : false;
}

void B1AMHSServer::setStorageLocationStateEnabled(int32 locationID)
{
    if (_storageLocationStateRepository) {
        _storageLocationStateRepository->setStorageLocationStateEnabled(locationID);
    }
}

void B1AMHSServer::setStorageLocationStateDisabled(int32 locationID)
{
    if (_storageLocationStateRepository) {
        _storageLocationStateRepository->setStorageLocationStateDisabled(locationID);
    }
}

bool B1AMHSServer::isStorageLocationStateEnabled(int32 locationID) const
{
    return _storageLocationStateRepository ? _storageLocationStateRepository->isStorageLocationStateEnabled(locationID) : false;
}

bool B1AMHSServer::setSystemStateInit()
{
    return _tsscStateRepository ? _tsscStateRepository->setSystemStateInit() : false;
}

bool B1AMHSServer::setSystemStatePausing()
{
    return _tsscStateRepository ? _tsscStateRepository->setSystemStatePausing() : false;
}

bool B1AMHSServer::setSystemStatePaused()
{
    return _tsscStateRepository ? _tsscStateRepository->setSystemStatePaused() : false;
}

bool B1AMHSServer::setSystemStateAuto()
{
    return _tsscStateRepository ? _tsscStateRepository->setSystemStateAuto() : false;
}

void B1AMHSServer::setSystemAvailStateInService()
{
    if (_tsscStateRepository) {
        _tsscStateRepository->setSystemAvailStateInService();
    }
}

void B1AMHSServer::setSystemAvailStateOutOfService()
{
    if (_tsscStateRepository) {
        _tsscStateRepository->setSystemAvailStateOutOfService();
    }
}

bool B1AMHSServer::isSystemStatePausing() const
{
    return _tsscStateRepository ? _tsscStateRepository->isSystemStatePausing() : false;
}

bool B1AMHSServer::isSystemStatePaused() const
{
    return _tsscStateRepository ? _tsscStateRepository->isSystemStatePaused() : false;
}

bool B1AMHSServer::isSystemStateAuto() const
{
    return _tsscStateRepository ? _tsscStateRepository->isSystemStateAuto() : false;
}

bool B1AMHSServer::isSystemAvailStateInService() const
{
    return _tsscStateRepository ? _tsscStateRepository->isSystemAvailStateInService() : false;
}

bool B1AMHSServer::isSystemAvailStateOutOfService() const
{
    return _tsscStateRepository ? _tsscStateRepository->isSystemAvailStateOutOfService() : false;
}

bool B1AMHSServer::setVehicleStateInstalled(int32 vehicleID)
{
    return _vehicleStateRepository ? _vehicleStateRepository->setVehicleStateInstalled(vehicleID) : false;
}

bool B1AMHSServer::setVehicleStateRemoved(int32 vehicleID)
{
    return _vehicleStateRepository ? _vehicleStateRepository->setVehicleStateRemoved(vehicleID) : false;
}

bool B1AMHSServer::setVehicleStateNotAssigned(int32 vehicleID)
{
    return _vehicleStateRepository ? _vehicleStateRepository->setVehicleStateNotAssigned(vehicleID) : false;
}

bool B1AMHSServer::setVehicleStateEnroute(int32 vehicleID)
{
    return _vehicleStateRepository ? _vehicleStateRepository->setVehicleStateEnroute(vehicleID) : false;
}

bool B1AMHSServer::setVehicleStateParked(int32 vehicleID)
{
    return _vehicleStateRepository ? _vehicleStateRepository->setVehicleStateParked(vehicleID) : false;
}

bool B1AMHSServer::setVehicleStateAcquiring(int32 vehicleID)
{
    return _vehicleStateRepository ? _vehicleStateRepository->setVehicleStateAcquiring(vehicleID) : false;
}

bool B1AMHSServer::setVehicleStateDepositing(int32 vehicleID)
{
    return _vehicleStateRepository ? _vehicleStateRepository->setVehicleStateDepositing(vehicleID) : false;
}

void B1AMHSServer::setVehicleAvailStateInService(int32 vehicleID)
{
    if (_vehicleStateRepository) {
        _vehicleStateRepository->setVehicleAvailStateInService(vehicleID);
    }
}

void B1AMHSServer::setVehicleAvailStateOutOfService(int32 vehicleID)
{
    if (_vehicleStateRepository) {
        _vehicleStateRepository->setVehicleAvailStateOutOfService(vehicleID);
    }
}

B1GEMDataHCACK::VALUE B1AMHSServer::onHostRemoteCommand(const B1String& rcmd)
{
    if (rcmd == "PAUSE") {
        if (nullptr == _tsscStateRepository) {
            return B1GEMDataHCACK::VALUE_CAN_NOT_PERFORM_NOW;
        }
        if (_tsscStateRepository->isSystemStatePausing() || _tsscStateRepository->isSystemStatePaused()) {
            return B1GEMDataHCACK::VALUE_REJECTED_ALREADY_IN_DESIRED_CONDITION;
        }
        return _tsscStateRepository->setSystemStatePausing() ? B1GEMDataHCACK::VALUE_ACKNOWLEDGED_COMMAND_WILL_BE_PERFORMED_WITH_COMPLETION_SIGNALED_LATER_BY_AN_EVENT
                                                              : B1GEMDataHCACK::VALUE_CAN_NOT_PERFORM_NOW;
    }
    if (rcmd == "RESUME") {
        if (nullptr == _tsscStateRepository) {
            return B1GEMDataHCACK::VALUE_CAN_NOT_PERFORM_NOW;
        }
        if (_tsscStateRepository->isSystemStateAuto()) {
            return B1GEMDataHCACK::VALUE_REJECTED_ALREADY_IN_DESIRED_CONDITION;
        }
        return _tsscStateRepository->setSystemStateAuto() ? B1GEMDataHCACK::VALUE_ACKNOWLEDGED_COMMAND_HAS_BEEN_PERFORMED
                                                          : B1GEMDataHCACK::VALUE_CAN_NOT_PERFORM_NOW;
    }
    return implOnRemoteCommand(rcmd);
}

B1GEMDataHCACK::VALUE B1AMHSServer::onHostTransferCommand(const B1AMHSTransferCommand& command)
{
    if (command._commandID.isEmpty() || command._carrierID.isEmpty() || command._sourcePort.isEmpty() || command._destPort.isEmpty()) {
        return B1GEMDataHCACK::VALUE_AT_LEAST_ONE_PARAMETER_IS_INVALID;
    }
    return implOnTransferCommand(command);
}
