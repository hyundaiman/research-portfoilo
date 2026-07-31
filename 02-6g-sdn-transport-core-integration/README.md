# SDN 기반 전송망 통합을 위한 6G 모바일 네트워크 구조 설계 및 구현

**Design and Implementation of 6G Mobile Network Architecture for SDN-based Transport Network Integration**

- **저자**: 남대현\*, 김응수, 조효준, 문수빈, 조용진, 전형준, 이재욱 (교신저자)
- **소속**: 국립부경대학교 정보통신공학전공
- **학회/대회**: 학부논문경진대회 (동계)
- **지원**: 2025년도 정부(과학기술정보통신부) 재원, 한국연구재단 지원 (No. RS-2025-00558169)

## 개요

5G-Advanced/6G 시대의 전송망 고도화 요구에 대응하기 위해, 5G 코어 네트워크(Open5GS)와 SDN 기반 전송망(ONOS, Mininet)을 GTP 터널링과 OpenFlow 경로 제어로 통합한 테스트베드를 설계·구현했습니다.

## 테스트베드 구성

[1편(ICOIN)](../01-icoin-converged-transport-core-testbed)의 3-VM 전송-코어 분리 구조를 5개 VM 규모로 확장한 테스트베드입니다.

- Ubuntu 20.04 + VirtualBox 7.0 기반 VM 5대
- VM1/VM2: UERANSIM 기반 UE/gNB
- VM3: L3 라우터 + Mininet 네트워크 에뮬레이터 (UE/gNB 구간 ↔ Core 구간 연결)
- VM4: Open5GS 기반 5G 코어
- VM5: ONOS 컨트롤러 + Mininet 기반 다이아몬드형 백홀 토폴로지(4-switch)

데이터는 UE → gNB → 에뮬레이터 → 5G 코어 UPF를 거쳐 GTP 터널로 캡슐화되고, UPF의 ogstun 인터페이스에서 터널이 종료된 뒤 SDN 백홀을 통해 목적지로 전달됩니다.

## 핵심 결과

- UE 등록 및 PDU 세션 수립, End-to-End ping 테스트로 정상 동작 검증 (패킷 손실 없음)
- Wireshark로 N3 구간(gNB-UPF) GTP-U 캡슐화 패킷과 UPF ogstun 인터페이스의 터널 종료를 패킷 레벨에서 확인
- 오픈소스만으로 5G 코어-전송망 통합 구조의 실현 가능성을 입증

## 향후 연구

상용 5G 장비 연동, 대규모 네트워크 환경 확장, 전송망 상태 기반 동적 경로 최적화 — 이후 [3편(하계)](../03-service-aware-dynamic-path-control)에서 서비스 인지형 동적 경로 제어로 이어집니다.

## 파일

- [`paper/paper.pdf`](./paper/paper.pdf) — 논문 원문
- [`figures/`](./figures) — 테스트베드 구성도, ONOS 백홀 토폴로지, Ping 검증 결과, GTP 패킷 분석 결과 등
